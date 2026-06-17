# FileDiffPro Phase 1 Stability Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** 完成阶段一稳定性升级：测试链路、编码自动检测、异步任务防覆盖、diff overview 插入显示。

**Architecture:** 保持现有 Qt Widgets/CMake 架构。修改集中在 `CMakeLists.txt`、`TextDocument`、`CodecManager`、`FileComparator`、`MainWindow`、`DiffScrollBar` 和现有测试文件，不重构整体 UI。

**Tech Stack:** C++17, Qt 5.15.2, Qt Widgets, Qt Concurrent, Qt Test, CMake, Visual Studio 2022 x64.

---

## Files

- Modify: `CMakeLists.txt` — 顶层启用 CTest。
- Modify: `src/CMakeLists.txt` — 测试输出目录和测试运行环境。
- Modify: `src/core/TextDocument.h` — 增加检测置信度/可选编码加载接口。
- Modify: `src/core/TextDocument.cpp` — 文件按 bytes 读取，调用 `CodecManager` 解码。
- Modify: `src/core/CodecManager.cpp` — 保证 UTF-8/UTF-16/GBK 检测和解码稳定。
- Modify: `src/core/FileComparator.h` — `ComparisonResult` 增加 `requestId`。
- Modify: `src/core/FileComparator.cpp` — 异步比较生成 requestId。
- Modify: `src/ui/MainWindow.h` — 保存当前 requestId。
- Modify: `src/ui/MainWindow.cpp` — 忽略旧异步结果，更新编码 UI。
- Modify: `src/ui/DiffScrollBar.cpp` — 插入块绘制最小标记。
- Modify: `tests/test_textdocument.cpp` — 增加编码加载测试。
- Modify: `tests/test_filecomparator.cpp` — 增加 requestId 测试。
- Modify: `tests/test_diffengine.cpp` or `tests/test_codecmanager.cpp` — 增加插入/编码覆盖。

---

## Task 1: 修复 CTest 和测试运行环境

**Files:**
- Modify: `CMakeLists.txt:11-14`
- Modify: `src/CMakeLists.txt:44-62`

- [ ] **Step 1: 添加顶层测试入口**

在 `CMakeLists.txt` 的 `find_package` 后加入：

```cmake
enable_testing()
```

- [ ] **Step 2: 统一测试输出目录**

在 `src/CMakeLists.txt` 的测试区域前加入：

```cmake
set(TEST_RUNTIME_DIR $<TARGET_FILE_DIR:FileDiffPro>)
```

为四个测试目标添加：

```cmake
set_target_properties(TestTextDocument PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})
set_target_properties(TestCodecManager PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})
set_target_properties(TestDiffEngine PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})
set_target_properties(TestFileComparator PROPERTIES RUNTIME_OUTPUT_DIRECTORY ${CMAKE_RUNTIME_OUTPUT_DIRECTORY})
```

如果 `CMAKE_RUNTIME_OUTPUT_DIRECTORY` 未设置，改用每个测试目标的 `RUNTIME_OUTPUT_DIRECTORY_RELEASE` 指向 `${CMAKE_CURRENT_BINARY_DIR}/Release`。

- [ ] **Step 3: 给测试设置工作目录**

把每个 `add_test` 改为：

```cmake
add_test(NAME TestTextDocument COMMAND $<TARGET_FILE:TestTextDocument>)
set_tests_properties(TestTextDocument PROPERTIES WORKING_DIRECTORY $<TARGET_FILE_DIR:FileDiffPro>)
```

其他三个测试同样处理。

- [ ] **Step 4: 构建并验证测试发现**

Run:

```powershell
cmake --build build --config Release
ctest --test-dir build -C Release --output-on-failure
```

Expected: CTest 能发现 4 个测试。若测试仍失败，失败原因应该是功能断言，而不是 `0xc0000135`。

---

## Task 2: 实现 TextDocument 自动编码检测

**Files:**
- Modify: `src/core/TextDocument.h`
- Modify: `src/core/TextDocument.cpp`
- Modify: `tests/test_textdocument.cpp`

- [ ] **Step 1: 写 UTF-8 BOM/GBK/UTF-16 测试**

在 `tests/test_textdocument.cpp` 增加三个测试函数，使用 `QTemporaryFile` 写入 bytes 后调用 `TextDocument::loadFromFile()`：

```cpp
void testLoadUtf8BomFile() {
    QTemporaryFile file;
    QVERIFY(file.open());
    file.write(QByteArray::fromHex("EFBBBF") + QByteArray("hello\nworld"));
    file.close();

    TextDocument doc;
    QVERIFY(doc.loadFromFile(file.fileName()));
    QCOMPARE(doc.content(), QString("hello\nworld"));
    QCOMPARE(doc.encoding(), QString("UTF-8"));
}
```

```cpp
void testLoadUtf16LeFile() {
    QTemporaryFile file;
    QVERIFY(file.open());
    QByteArray data = QByteArray::fromHex("FFFE680065006C006C006F00");
    file.write(data);
    file.close();

    TextDocument doc;
    QVERIFY(doc.loadFromFile(file.fileName()));
    QCOMPARE(doc.content(), QString("hello"));
    QVERIFY(doc.encoding().contains("UTF-16"));
}
```

```cpp
void testLoadGbkFile() {
    QTemporaryFile file;
    QVERIFY(file.open());
    file.write(QByteArray::fromHex("D6D0CEC4"));
    file.close();

    TextDocument doc;
    QVERIFY(doc.loadFromFile(file.fileName()));
    QCOMPARE(doc.content(), QString::fromUtf8("中文"));
    QCOMPARE(doc.encoding(), QString("GBK"));
}
```

- [ ] **Step 2: 运行测试确认失败**

Run:

```powershell
cmake --build build --config Release
ctest --test-dir build -C Release -R TestTextDocument --output-on-failure
```

Expected: 新编码测试失败。

- [ ] **Step 3: 修改 TextDocument 接口**

在 `src/core/TextDocument.h` 增加：

```cpp
double encodingConfidence() const { return m_encodingConfidence; }
```

private 增加：

```cpp
double m_encodingConfidence;
```

构造函数初始化为 `0.0`。

- [ ] **Step 4: 修改文件读取实现**

在 `src/core/TextDocument.cpp` 引入：

```cpp
#include "CodecManager.h"
```

将 `loadFromFile()` 中 QTextStream 固定 UTF-8 读取逻辑替换为：

```cpp
QByteArray data = file.readAll();
auto detection = CodecManager::instance()->detectEncoding(data);
if (!detection.error.isEmpty()) {
    m_errorString = detection.error;
    m_isValid = false;
    return false;
}

QString decoded = CodecManager::instance()->decode(data, detection.encoding);
if (decoded.isNull()) {
    m_errorString = QString("Cannot decode file with encoding: %1").arg(detection.encoding);
    m_isValid = false;
    return false;
}

m_content = decoded;
m_lines = m_content.split('\n');
m_encoding = detection.encoding;
m_encodingConfidence = detection.confidence;
m_isValid = true;
```

- [ ] **Step 5: 运行 TextDocument 测试**

Run:

```powershell
cmake --build build --config Release
ctest --test-dir build -C Release -R TestTextDocument --output-on-failure
```

Expected: TestTextDocument PASS。

---

## Task 3: 稳定 CodecManager 检测和解码

**Files:**
- Modify: `src/core/CodecManager.cpp`
- Modify: `tests/test_codecmanager.cpp`

- [ ] **Step 1: 添加 BOM 和 GBK 检测测试**

在 `tests/test_codecmanager.cpp` 增加：

```cpp
void testUtf8BomDetection() {
    QByteArray data = QByteArray::fromHex("EFBBBF") + QByteArray("hello");
    auto result = CodecManager::instance()->detectEncoding(data);
    QCOMPARE(result.encoding, QString("UTF-8"));
    QVERIFY(result.confidence >= 0.9);
}
```

```cpp
void testUtf16LeBomDetection() {
    QByteArray data = QByteArray::fromHex("FFFE68006500");
    auto result = CodecManager::instance()->detectEncoding(data);
    QVERIFY(result.encoding.contains("UTF-16"));
    QVERIFY(result.confidence >= 0.9);
}
```

```cpp
void testGbkDecode() {
    QString text = CodecManager::instance()->decode(QByteArray::fromHex("D6D0CEC4"), "GBK");
    QCOMPARE(text, QString::fromUtf8("中文"));
}
```

- [ ] **Step 2: 运行测试确认当前行为**

Run:

```powershell
ctest --test-dir build -C Release -R TestCodecManager --output-on-failure
```

Expected: 若失败，按 Step 3 修复。

- [ ] **Step 3: 保证检测顺序**

`CodecManager::detectEncoding()` 检测顺序应为：

1. 空数据返回 UTF-8，confidence 1.0。
2. UTF-8 BOM。
3. UTF-16 LE BOM。
4. UTF-16 BE BOM。
5. 合法 UTF-8。
6. UTF-16 heuristic。
7. GBK heuristic。
8. 默认 UTF-8，低置信度。

- [ ] **Step 4: 运行 CodecManager 测试**

Run:

```powershell
cmake --build build --config Release
ctest --test-dir build -C Release -R TestCodecManager --output-on-failure
```

Expected: TestCodecManager PASS。

---

## Task 4: 异步比较增加 requestId 防旧结果覆盖

**Files:**
- Modify: `src/core/FileComparator.h`
- Modify: `src/core/FileComparator.cpp`
- Modify: `src/ui/MainWindow.h`
- Modify: `src/ui/MainWindow.cpp`
- Modify: `tests/test_filecomparator.cpp`

- [ ] **Step 1: 增加 requestId 到 ComparisonResult**

在 `FileComparator::ComparisonResult` 增加：

```cpp
quint64 requestId;
```

构造函数改为：

```cpp
ComparisonResult() : success(false), requestId(0) {}
```

- [ ] **Step 2: FileComparator 增加计数器**

在 `FileComparator.h` private 增加：

```cpp
quint64 m_nextRequestId;
```

构造函数初始化：

```cpp
, m_nextRequestId(0)
```

- [ ] **Step 3: 异步接口设置 requestId**

`compareFilesAsync()` 中：

```cpp
const quint64 requestId = ++m_nextRequestId;
QFuture<ComparisonResult> future = QtConcurrent::run([this, leftPath, rightPath, requestId]() {
    ComparisonResult result = compareFiles(leftPath, rightPath);
    result.requestId = requestId;
    return result;
});
```

`compareTextsAsync()` 同样设置 `requestId`。

- [ ] **Step 4: MainWindow 保存当前 requestId**

在 `MainWindow.h` 增加：

```cpp
quint64 m_currentRequestId;
```

初始化为 `0`。在发起异步比较后记录当前请求，或在收到结果后只接受大于等于当前已接受 id 的结果。

- [ ] **Step 5: 忽略旧结果**

在 `MainWindow::onComparisonFinished()` 开头加入：

```cpp
if (result.requestId != 0 && result.requestId < m_currentRequestId) {
    return;
}
if (result.requestId != 0) {
    m_currentRequestId = result.requestId;
}
```

- [ ] **Step 6: 运行比较测试**

Run:

```powershell
cmake --build build --config Release
ctest --test-dir build -C Release -R TestFileComparator --output-on-failure
```

Expected: TestFileComparator PASS。

---

## Task 5: 修复 diff overview 插入块显示

**Files:**
- Modify: `src/ui/DiffScrollBar.cpp`
- Modify: `src/ui/DiffScrollBar.h` if signal is needed later
- Modify: `src/ui/MainWindow.cpp`

- [ ] **Step 1: 阅读当前绘制逻辑**

重点检查 `DiffScrollBar::paintDiffOverview()` 中对 `oldStart/oldEnd` 的使用。

- [ ] **Step 2: 修改插入块坐标**

在绘制每个 change 时使用：

```cpp
int startLine = change.oldStart;
int endLine = change.oldEnd;
if (change.type == DiffEngine::Inserted) {
    startLine = change.newStart;
    endLine = change.newEnd;
}
if (endLine <= startLine) {
    endLine = startLine + 1;
}
```

计算像素高度时保证：

```cpp
int markerHeight = qMax(2, endY - startY);
```

- [ ] **Step 3: MainWindow overview 行数取左右最大值**

把：

```cpp
m_diffScrollBar->setLineCount(result.leftDocument.lines().size());
```

改为：

```cpp
m_diffScrollBar->setLineCount(qMax(result.leftDocument.lines().size(), result.rightDocument.lines().size()));
```

- [ ] **Step 4: 构建验证**

Run:

```powershell
cmake --build build --config Release
```

Expected: Release 构建成功。

---

## Task 6: 阶段一总验证

**Files:**
- No source changes unless verification fails.

- [ ] **Step 1: 完整构建**

Run:

```powershell
cmake --build build --config Release
```

Expected: `build\src\Release\FileDiffPro.exe` 生成成功，windeployqt 成功。

- [ ] **Step 2: 完整测试**

Run:

```powershell
ctest --test-dir build -C Release --output-on-failure
```

Expected: 4 个测试全部 PASS。

- [ ] **Step 3: 启动程序**

Run:

```powershell
Start-Process -FilePath "D:\code\VibeCoding\Comparison\build\src\Release\FileDiffPro.exe"
```

Expected: 程序启动成功。

- [ ] **Step 4: 手动验收**

验证：

- UTF-8/GBK/UTF-16 文件能打开。
- 快速连续打开两组文件不会显示旧结果。
- 插入/删除/修改都在 overview 显示。
- 状态栏无错误。

---

## Self-Review

Spec coverage:

- 测试链路：Task 1, Task 6。
- 编码自动检测：Task 2, Task 3。
- 异步旧结果防覆盖：Task 4。
- diff overview 插入显示：Task 5。
- 阶段一验收：Task 6。

Placeholder scan:

- 无 TBD/TODO。
- 所有修改目标都有文件路径和验证命令。

Type consistency:

- `requestId` 使用 `quint64`。
- `encodingConfidence()` 返回 `double`。
- CTest 命令统一使用 `ctest --test-dir build -C Release --output-on-failure`。
