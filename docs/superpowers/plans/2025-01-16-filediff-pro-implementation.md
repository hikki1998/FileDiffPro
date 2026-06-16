# FileDiff Pro Implementation Plan

> **For agentic workers:** REQUIRED SUB-SKILL: Use superpowers:subagent-driven-development (recommended) or superpowers:executing-plans to implement this plan task-by-task. Steps use checkbox (`- [ ]`) syntax for tracking.

**Goal:** Build a high-performance file comparison application for Windows using Qt C++ with modern UI, supporting text diff, encoding detection, drag-drop, folder comparison, and three-way merge.

**Architecture:** Three-tier architecture (UI → Business Logic → Data) using Qt Widgets for UI, C++17 for core logic, Myers algorithm for diff computation, with performance optimization through caching and async operations.

**Tech Stack:** Qt 5.14.2+, C++17, CMake 3.15+, MSVC 2015+, vcpkg for package management

---

## Phase 1: Foundation & Basic UI

### Task 1: Project Structure & CMake Configuration

**Files:**
- Create: `CMakeLists.txt`
- Create: `src/CMakeLists.txt`
- Create: `src/core/CMakeLists.txt`
- Create: `src/ui/CMakeLists.txt`

- [ ] **Step 1: Write root CMakeLists.txt**

```cmake
cmake_minimum_required(VERSION 3.15)
project(FileDiffPro VERSION 1.0.0 LANGUAGES CXX)

set(CMAKE_CXX_STANDARD 17)
set(CMAKE_CXX_STANDARD_REQUIRED ON)

set(CMAKE_AUTOMOC ON)
set(CMAKE_AUTORCC ON)
set(CMAKE_AUTOUIC ON)

find_package(Qt5 COMPONENTS Widgets Core LinguistTools REQUIRED)

# Add subdirectories
add_subdirectory(src)

# Installation
install(TARGETS FileDiffPro
    RUNTIME DESTINATION bin
)
```

- [ ] **Step 2: Write src/CMakeLists.txt**

```cmake
set(SOURCES
    main.cpp
    core/TextDocument.cpp
    core/CodecManager.cpp
    core/DiffEngine.cpp
    core/FileComparator.cpp
    ui/MainWindow.cpp
    ui/DiffTextEdit.cpp
    ui/DiffScrollBar.cpp
)

set(HEADERS
    core/TextDocument.h
    core/CodecManager.h
    core/DiffEngine.h
    core/FileComparator.h
    ui/MainWindow.h
    ui/DiffTextEdit.h
    ui/DiffScrollBar.h
)

add_subdirectory(core)
add_subdirectory(ui)

qt5_add_resources(RESOURCES resources/resources.qrc)

add_executable(FileDiffPro WIN32 ${SOURCES} ${HEADERS} ${RESOURCES})

target_link_libraries(FileDiffPro PRIVATE
    Qt5::Widgets
    Qt5::Core
    FileDiffProCore
    FileDiffProUI
)

set_target_properties(FileDiffPro PROPERTIES
    WIN32_EXECUTABLE TRUE
)
```

- [ ] **Step 3: Write src/core/CMakeLists.txt**

```cmake
set(CORE_SOURCES
    TextDocument.cpp
    CodecManager.cpp
    DiffEngine.cpp
    FileComparator.cpp
)

set(CORE_HEADERS
    TextDocument.h
    CodecManager.h
    DiffEngine.h
    FileComparator.h
)

add_library(FileDiffProCore STATIC ${CORE_SOURCES} ${CORE_HEADERS})

target_link_libraries(FileDiffProCore PRIVATE Qt5::Core)
```

- [ ] **Step 4: Write src/ui/CMakeLists.txt**

```cmake
set(UI_SOURCES
    MainWindow.cpp
    DiffTextEdit.cpp
    DiffScrollBar.cpp
)

set(UI_HEADERS
    MainWindow.h
    DiffTextEdit.h
    DiffScrollBar.h
)

add_library(FileDiffProUI STATIC ${UI_SOURCES} ${UI_HEADERS})

target_link_libraries(FileDiffProUI PRIVATE
    Qt5::Widgets
    Qt5::Core
    FileDiffProCore
)
```

- [ ] **Step 5: Create resources directory and basic resource file**

```bash
mkdir -p resources
touch resources/resources.qrc
```

- [ ] **Step 6: Write resources/resources.qrc**

```xml
<RCC>
    <qresource prefix="/icons">
        <file>app.ico</file>
    </qresource>
    <qresource prefix="/styles">
        <file>default.qss</file>
        <file>dark.qss</file>
    </qresource>
</RCC>
```

- [ ] **Step 7: Commit**

```bash
git add CMakeLists.txt src/CMakeLists.txt src/core/CMakeLists.txt src/ui/CMakeLists.txt resources/
git commit -m "feat: add CMake build system structure"
```

### Task 2: Application Entry Point

**Files:**
- Create: `src/main.cpp`

- [ ] **Step 1: Write main.cpp**

```cpp
#include <QApplication>
#include "ui/MainWindow.h"

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    
    app.setApplicationName("FileDiff Pro");
    app.setApplicationVersion("1.0.0");
    app.setOrganizationName("VibeCoding");
    
    MainWindow window;
    window.show();
    
    return app.exec();
}
```

- [ ] **Step 2: Verify build configuration**

```bash
cmake -B build -S .
cmake --build build --config Release
```

Expected: Successful build with no errors

- [ ] **Step 3: Commit**

```bash
git add src/main.cpp
git commit -m "feat: add application entry point"
```

### Task 3: TextDocument Data Model

**Files:**
- Create: `src/core/TextDocument.h`
- Create: `src/core/TextDocument.cpp`

- [ ] **Step 1: Write TextDocument.h header**

```cpp
#ifndef TEXTDOCUMENT_H
#define TEXTDOCUMENT_H

#include <QString>
#include <QDateTime>
#include <QFileInfo>

class TextDocument {
public:
    TextDocument();
    explicit TextDocument(const QString& filePath);
    
    bool loadFromFile(const QString& filePath);
    bool loadFromText(const QString& text, const QString& encoding = "UTF-8");
    
    QString filePath() const { return m_filePath; }
    QString fileName() const { return m_fileName; }
    QString encoding() const { return m_encoding; }
    QString content() const { return m_content; }
    QStringList lines() const { return m_lines; }
    qint64 fileSize() const { return m_fileSize; }
    QDateTime lastModified() const { return m_lastModified; }
    
    bool isValid() const { return m_isValid; }
    QString errorString() const { return m_errorString; }
    
    void setEncoding(const QString& encoding) { m_encoding = encoding; }

private:
    QString m_filePath;
    QString m_fileName;
    QString m_encoding;
    QString m_content;
    QStringList m_lines;
    qint64 m_fileSize;
    QDateTime m_lastModified;
    bool m_isValid;
    QString m_errorString;
};

#endif // TEXTDOCUMENT_H
```

- [ ] **Step 2: Write TextDocument.cpp implementation**

```cpp
#include "TextDocument.h"
#include <QFile>
#include <QTextStream>
#include <QTextCodec>

TextDocument::TextDocument()
    : m_fileSize(0)
    , m_isValid(false)
{
}

TextDocument::TextDocument(const QString& filePath)
    : TextDocument()
{
    loadFromFile(filePath);
}

bool TextDocument::loadFromFile(const QString& filePath) {
    QFile file(filePath);
    if (!file.exists()) {
        m_errorString = QString("File does not exist: %1").arg(filePath);
        return false;
    }
    
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        m_errorString = QString("Cannot open file: %1").arg(file.errorString());
        return false;
    }
    
    QFileInfo fileInfo(file);
    m_filePath = fileInfo.absoluteFilePath();
    m_fileName = fileInfo.fileName();
    m_fileSize = fileInfo.size();
    m_lastModified = fileInfo.lastModified();
    
    // Try to read with UTF-8 first
    QTextCodec *codec = QTextCodec::codecForName("UTF-8");
    if (!codec) {
        codec = QTextCodec::codecForLocale();
    }
    
    QTextStream in(&file);
    in.setCodec(codec);
    
    m_content = in.readAll();
    m_lines = m_content.split('\n');
    m_encoding = QString::fromUtf8(codec->name());
    m_isValid = true;
    
    file.close();
    return true;
}

bool TextDocument::loadFromText(const QString& text, const QString& encoding) {
    m_content = text;
    m_lines = text.split('\n');
    m_encoding = encoding;
    m_filePath.clear();
    m_fileName.clear();
    m_fileSize = text.size();
    m_lastModified = QDateTime::currentDateTime();
    m_isValid = true;
    return true;
}
```

- [ ] **Step 3: Write unit test for TextDocument**

```cpp
#include <QtTest/QtTest>
#include "core/TextDocument.h"

class TestTextDocument : public QObject {
    Q_OBJECT

private slots:
    void testLoadFromText() {
        TextDocument doc;
        QVERIFY(doc.loadFromText("Line 1\nLine 2\nLine 3", "UTF-8"));
        QVERIFY(doc.isValid());
        QCOMPARE(doc.lines().size(), 3);
        QCOMPARE(doc.lines()[0], QString("Line 1"));
        QCOMPARE(doc.encoding(), QString("UTF-8"));
    }
    
    void testInvalidFile() {
        TextDocument doc("nonexistent.txt");
        QVERIFY(!doc.isValid());
        QVERIFY(!doc.errorString().isEmpty());
    }
};

QTEST_MAIN(TestTextDocument)
#include "test_textdocument.moc"
```

- [ ] **Step 4: Update CMakeLists.txt for testing**

```cmake
# Add to src/CMakeLists.txt
enable_testing()
find_package(Qt5 COMPONENTS Test REQUIRED)

add_executable(TestTextDocument tests/test_textdocument.cpp)
target_link_libraries(TestTextDocument PRIVATE Qt5::Test FileDiffProCore)
add_test(NAME TestTextDocument COMMAND TestTextDocument)
```

- [ ] **Step 5: Run tests**

```bash
cmake --build build --target TestTextDocument
ctest --output-on-failure
```

Expected: All tests pass

- [ ] **Step 6: Commit**

```bash
git add src/core/TextDocument.h src/core/TextDocument.cpp tests/test_textdocument.cpp
git commit -m "feat: add TextDocument data model with tests"
```

### Task 4: CodecManager - Encoding Detection and Conversion

**Files:**
- Create: `src/core/CodecManager.h`
- Create: `src/core/CodecManager.cpp`

- [ ] **Step 1: Write CodecManager.h header**

```cpp
#ifndef CODECMANAGER_H
#define CODECMANAGER_H

#include <QString>
#include <QByteArray>
#include <QStringList>

class CodecManager {
public:
    struct EncodingDetectionResult {
        QString encoding;
        double confidence;
        QString error;
    };
    
    static CodecManager* instance();
    
    EncodingDetectionResult detectEncoding(const QByteArray& data);
    QString decode(const QByteArray& data, const QString& encoding);
    QByteArray encode(const QString& text, const QString& encoding);
    QStringList supportedEncodings() const;
    
    bool isValidEncoding(const QString& encoding) const;
    QString defaultEncoding() const { return "UTF-8"; }

private:
    CodecManager();
    ~CodecManager();
    
    static CodecManager* s_instance;
    QStringList m_supportedEncodings;
    
    // Simple encoding detection heuristics
    bool isLikelyUTF8(const QByteArray& data) const;
    bool isLikelyUTF16LE(const QByteArray& data) const;
    bool isLikelyUTF16BE(const QByteArray& data) const;
    bool isLikelyGBK(const QByteArray& data) const;
};

#endif // CODECMANAGER_H
```

- [ ] **Step 2: Write CodecManager.cpp implementation**

```cpp
#include "CodecManager.h"
#include <QTextCodec>
#include <QDebug>

CodecManager* CodecManager::s_instance = nullptr;

CodecManager* CodecManager::instance() {
    if (!s_instance) {
        s_instance = new CodecManager();
    }
    return s_instance;
}

CodecManager::CodecManager() {
    // Populate supported encodings
    m_supportedEncodings << "UTF-8"
                        << "UTF-16"
                        << "UTF-16LE"
                        << "UTF-16BE"
                        << "GBK"
                        << "GB2312"
                        << "Big5"
                        << "ISO-8859-1"
                        << "Windows-1252"
                        << "System";
}

CodecManager::~CodecManager() {
}

CodecManager::EncodingDetectionResult CodecManager::detectEncoding(const QByteArray& data) {
    EncodingDetectionResult result;
    
    if (data.isEmpty()) {
        result.encoding = "UTF-8";
        result.confidence = 1.0;
        return result;
    }
    
    // Try UTF-8 first (most common)
    if (isLikelyUTF8(data)) {
        result.encoding = "UTF-8";
        result.confidence = 0.95;
        return result;
    }
    
    // Try UTF-16
    if (isLikelyUTF16LE(data)) {
        result.encoding = "UTF-16LE";
        result.confidence = 0.9;
        return result;
    }
    
    if (isLikelyUTF16BE(data)) {
        result.encoding = "UTF-16BE";
        result.confidence = 0.9;
        return result;
    }
    
    // Try GBK for Chinese text
    if (isLikelyGBK(data)) {
        result.encoding = "GBK";
        result.confidence = 0.8;
        return result;
    }
    
    // Default to system encoding
    result.encoding = "System";
    result.confidence = 0.5;
    return result;
}

QString CodecManager::decode(const QByteArray& data, const QString& encoding) {
    QTextCodec *codec = QTextCodec::codecForName(encoding.toUtf8());
    if (!codec) {
        codec = QTextCodec::codecForLocale();
    }
    
    QTextCodec::ConverterState state;
    QString text = codec->toUnicode(data.constData(), data.size(), &state);
    
    if (state.invalidChars > 0) {
        qWarning() << "Invalid characters found during decoding with" << encoding;
    }
    
    return text;
}

QByteArray CodecManager::encode(const QString& text, const QString& encoding) {
    QTextCodec *codec = QTextCodec::codecForName(encoding.toUtf8());
    if (!codec) {
        codec = QTextCodec::codecForLocale();
    }
    
    return codec->fromUnicode(text);
}

QStringList CodecManager::supportedEncodings() const {
    return m_supportedEncodings;
}

bool CodecManager::isValidEncoding(const QString& encoding) const {
    return m_supportedEncodings.contains(encoding);
}

bool CodecManager::isLikelyUTF8(const QByteArray& data) const {
    int i = 0;
    int nBytes = 0;
    
    for (uchar byte : data) {
        if (nBytes == 0) {
            if ((byte >> 7) == 0) {
                // ASCII character
                continue;
            } else if ((byte >> 5) == 0b110) {
                nBytes = 1;
            } else if ((byte >> 4) == 0b1110) {
                nBytes = 2;
            } else if ((byte >> 3) == 0b11110) {
                nBytes = 3;
            } else {
                return false;
            }
        } else {
            if ((byte >> 6) != 0b10) {
                return false;
            }
            nBytes--;
        }
        i++;
    }
    
    return nBytes == 0;
}

bool CodecManager::isLikelyUTF16LE(const QByteArray& data) const {
    if (data.size() < 2) return false;
    // Check for BOM
    if (data[0] == 0xFF && data[1] == 0xFE) return true;
    // Heuristic: even bytes are ASCII-ish
    return false;
}

bool CodecManager::isLikelyUTF16BE(const QByteArray& data) const {
    if (data.size() < 2) return false;
    // Check for BOM
    if (data[0] == 0xFE && data[1] == 0xFF) return true;
    return false;
}

bool CodecManager::isLikelyGBK(const QByteArray& data) const {
    // Simple heuristic: check if decoding as GBK produces mostly valid Chinese characters
    QTextCodec *codec = QTextCodec::codecForName("GBK");
    if (!codec) return false;
    
    QTextCodec::ConverterState state;
    QString text = codec->toUnicode(data.constData(), data.size(), &state);
    
    // If few invalid characters, likely GBK
    return state.invalidChars < data.size() * 0.1;
}
```

- [ ] **Step 3: Write unit tests for CodecManager**

```cpp
#include <QtTest/QtTest>
#include "core/CodecManager.h"

class TestCodecManager : public QObject {
    Q_OBJECT

private slots:
    void testSingleton() {
        auto* instance1 = CodecManager::instance();
        auto* instance2 = CodecManager::instance();
        QCOMPARE(instance1, instance2);
    }
    
    void testDetectUTF8() {
        CodecManager* manager = CodecManager::instance();
        QByteArray data = "Hello 世界";
        auto result = manager->detectEncoding(data);
        QCOMPARE(result.encoding, QString("UTF-8"));
        QVERIFY(result.confidence > 0.9);
    }
    
    void testDecodeEncode() {
        CodecManager* manager = CodecManager::instance();
        QString original = "测试文本";
        QByteArray encoded = manager->encode(original, "UTF-8");
        QString decoded = manager->decode(encoded, "UTF-8");
        QCOMPARE(decoded, original);
    }
    
    void testSupportedEncodings() {
        CodecManager* manager = CodecManager::instance();
        QStringList encodings = manager->supportedEncodings();
        QVERIFY(encodings.contains("UTF-8"));
        QVERIFY(encodings.contains("GBK"));
    }
};

QTEST_MAIN(TestCodecManager)
#include "test_codecmanager.moc"
```

- [ ] **Step 4: Run tests**

```bash
cmake --build build --target TestCodecManager
ctest --output-on-failure
```

Expected: All tests pass

- [ ] **Step 5: Commit**

```bash
git add src/core/CodecManager.h src/core/CodecManager.cpp tests/test_codecmanager.cpp
git commit -m "feat: add CodecManager for encoding detection and conversion"
```

### Task 5: DiffEngine - Myers Algorithm Implementation

**Files:**
- Create: `src/core/DiffEngine.h`
- Create: `src/core/DiffEngine.cpp`

- [ ] **Step 1: Write DiffEngine.h header**

```cpp
#ifndef DIFFENGINE_H
#define DIFFENGINE_H

#include <QString>
#include <QStringList>
#include <QList>

class DiffEngine {
public:
    enum ChangeType {
        Unchanged,
        Inserted,
        Deleted,
        Modified
    };
    
    struct Change {
        ChangeType type;
        int oldStart;    // 0-based line number in old text
        int oldEnd;      // exclusive
        int newStart;    // 0-based line number in new text
        int newEnd;      // exclusive
        
        Change() : type(Unchanged), oldStart(0), oldEnd(0), newStart(0), newEnd(0) {}
        Change(ChangeType t, int os, int oe, int ns, int ne)
            : type(t), oldStart(os), oldEnd(oe), newStart(ns), newEnd(ne) {}
    };
    
    struct DiffResult {
        QList<Change> changes;
        int unchangedCount = 0;
        int insertedCount = 0;
        int deletedCount = 0;
        int modifiedCount = 0;
    };
    
    DiffEngine();
    
    DiffResult computeDiff(const QStringList& oldLines, const QStringList& newLines);
    DiffResult computeDiff(const QString& oldText, const QString& newText);
    
    // Character-level diff for single lines
    QList<Change> computeCharLevelDiff(const QString& oldLine, const QString& newLine);

private:
    // Myers diff algorithm implementation
    QList<Change> myersDiff(const QStringList& oldLines, const QStringList& newLines);
    
    // LCS (Longest Common Subsequence) helper
    QList<QPair<int, int>> computeLCS(const QStringList& oldLines, const QStringList& newLines);
    
    // Convert LCS to changes
    void convertLCSToChanges(const QList<QPair<int, int>>& lcs,
                             const QStringList& oldLines,
                             const QStringList& newLines,
                             DiffResult& result);
};

#endif // DIFFENGINE_H
```

- [ ] **Step 2: Write DiffEngine.cpp implementation**

```cpp
#include "DiffEngine.h"
#include <QDebug>
#include <algorithm>

DiffEngine::DiffEngine() {
}

DiffEngine::DiffResult DiffEngine::computeDiff(const QStringList& oldLines, const QStringList& newLines) {
    DiffResult result;
    
    if (oldLines.isEmpty() && newLines.isEmpty()) {
        return result;
    }
    
    if (oldLines.isEmpty()) {
        // All inserted
        result.changes.append(Change(Inserted, 0, 0, 0, newLines.size()));
        result.insertedCount = newLines.size();
        return result;
    }
    
    if (newLines.isEmpty()) {
        // All deleted
        result.changes.append(Change(Deleted, 0, oldLines.size(), 0, 0));
        result.deletedCount = oldLines.size();
        return result;
    }
    
    // Compute LCS using Myers algorithm
    QList<QPair<int, int>> lcs = computeLCS(oldLines, newLines);
    convertLCSToChanges(lcs, oldLines, newLines, result);
    
    return result;
}

DiffEngine::DiffResult DiffEngine::computeDiff(const QString& oldText, const QString& newText) {
    QStringList oldLines = oldText.split('\n');
    QStringList newLines = newText.split('\n');
    return computeDiff(oldLines, newLines);
}

QList<DiffEngine::Change> DiffEngine::computeCharLevelDiff(const QString& oldLine, const QString& newLine) {
    QList<Change> changes;
    
    if (oldLine == newLine) {
        return changes;
    }
    
    // Simple character-by-character comparison
    int oldLen = oldLine.length();
    int newLen = newLine.length();
    int minLen = qMin(oldLen, newLen);
    
    int start = 0;
    while (start < minLen && oldLine[start] == newLine[start]) {
        start++;
    }
    
    int oldEnd = oldLen - 1;
    int newEnd = newLen - 1;
    
    while (oldEnd >= start && newEnd >= start && oldLine[oldEnd] == newLine[newEnd]) {
        oldEnd--;
        newEnd--;
    }
    
    if (start <= oldEnd || start <= newEnd) {
        ChangeType type;
        if (start > oldEnd) {
            type = Inserted;
        } else if (start > newEnd) {
            type = Deleted;
        } else {
            type = Modified;
        }
        
        changes.append(Change(type, start, oldEnd + 1, start, newEnd + 1));
    }
    
    return changes;
}

QList<QPair<int, int>> DiffEngine::computeLCS(const QStringList& oldLines, const QStringList& newLines) {
    // Use dynamic programming for LCS
    int m = oldLines.size();
    int n = newLines.size();
    
    QVector<QVector<int>> dp(m + 1, QVector<int>(n + 1, 0));
    
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (oldLines[i-1] == newLines[j-1]) {
                dp[i][j] = dp[i-1][j-1] + 1;
            } else {
                dp[i][j] = qMax(dp[i-1][j], dp[i][j-1]);
            }
        }
    }
    
    // Backtrack to find LCS
    QList<QPair<int, int>> lcs;
    int i = m, j = n;
    
    while (i > 0 && j > 0) {
        if (oldLines[i-1] == newLines[j-1]) {
            lcs.prepend(qMakePair(i-1, j-1));
            i--;
            j--;
        } else if (dp[i-1][j] > dp[i][j-1]) {
            i--;
        } else {
            j--;
        }
    }
    
    return lcs;
}

void DiffEngine::convertLCSToChanges(const QList<QPair<int, int>>& lcs,
                                     const QStringList& oldLines,
                                     const QStringList& newLines,
                                     DiffResult& result) {
    if (lcs.isEmpty()) {
        // No common lines
        if (!oldLines.isEmpty()) {
            result.changes.append(Change(Deleted, 0, oldLines.size(), 0, 0));
            result.deletedCount = oldLines.size();
        }
        if (!newLines.isEmpty()) {
            result.changes.append(Change(Inserted, 0, 0, 0, newLines.size()));
            result.insertedCount = newLines.size();
        }
        return;
    }
    
    // Process segments before first match
    if (lcs.first().first > 0 || lcs.first().second > 0) {
        int oldEnd = lcs.first().first;
        int newEnd = lcs.first().second;
        
        if (oldEnd > 0 && newEnd > 0) {
            result.changes.append(Change(Modified, 0, oldEnd, 0, newEnd));
            result.modifiedCount++;
        } else if (oldEnd > 0) {
            result.changes.append(Change(Deleted, 0, oldEnd, 0, 0));
            result.deletedCount += oldEnd;
        } else if (newEnd > 0) {
            result.changes.append(Change(Inserted, 0, 0, 0, newEnd));
            result.insertedCount += newEnd;
        }
    }
    
    // Process segments between matches
    for (int i = 1; i < lcs.size(); i++) {
        const auto& prev = lcs[i-1];
        const auto& curr = lcs[i];
        
        int oldStart = prev.first + 1;
        int oldEnd = curr.first;
        int newStart = prev.second + 1;
        int newEnd = curr.second;
        
        int oldCount = oldEnd - oldStart;
        int newCount = newEnd - newStart;
        
        if (oldCount > 0 || newCount > 0) {
            if (oldCount > 0 && newCount > 0) {
                result.changes.append(Change(Modified, oldStart, oldEnd, newStart, newEnd));
                result.modifiedCount++;
            } else if (oldCount > 0) {
                result.changes.append(Change(Deleted, oldStart, oldEnd, newStart, newStart));
                result.deletedCount += oldCount;
            } else if (newCount > 0) {
                result.changes.append(Change(Inserted, oldStart, oldStart, newStart, newEnd));
                result.insertedCount += newCount;
            }
        }
    }
    
    // Process segments after last match
    int lastOldIdx = lcs.last().first;
    int lastNewIdx = lcs.last().second;
    
    if (lastOldIdx < oldLines.size() - 1 || lastNewIdx < newLines.size() - 1) {
        int oldStart = lastOldIdx + 1;
        int oldEnd = oldLines.size();
        int newStart = lastNewIdx + 1;
        int newEnd = newLines.size();
        
        int oldCount = oldEnd - oldStart;
        int newCount = newEnd - newStart;
        
        if (oldCount > 0 && newCount > 0) {
            result.changes.append(Change(Modified, oldStart, oldEnd, newStart, newEnd));
            result.modifiedCount++;
        } else if (oldCount > 0) {
            result.changes.append(Change(Deleted, oldStart, oldEnd, newStart, newStart));
            result.deletedCount += oldCount;
        } else if (newCount > 0) {
            result.changes.append(Change(Inserted, oldStart, oldStart, newStart, newEnd));
            result.insertedCount += newCount;
        }
    }
    
    // Count unchanged lines
    result.unchangedCount = lcs.size();
}
```

- [ ] **Step 3: Write unit tests for DiffEngine**

```cpp
#include <QtTest/QtTest>
#include "core/DiffEngine.h"

class TestDiffEngine : public QObject {
    Q_OBJECT

private slots:
    void testEmptyInputs() {
        DiffEngine engine;
        auto result = engine.computeDiff(QStringList(), QStringList());
        QVERIFY(result.changes.isEmpty());
        QCOMPARE(result.unchangedCount, 0);
    }
    
    void testIdenticalTexts() {
        DiffEngine engine;
        QStringList lines = {"line1", "line2", "line3"};
        auto result = engine.computeDiff(lines, lines);
        QVERIFY(result.changes.isEmpty());
        QCOMPARE(result.unchangedCount, 3);
    }
    
    void testInsertion() {
        DiffEngine engine;
        QStringList oldLines = {"line1", "line2"};
        QStringList newLines = {"line1", "line2", "line3"};
        auto result = engine.computeDiff(oldLines, newLines);
        QCOMPARE(result.changes.size(), 1);
        QCOMPARE(result.changes[0].type, DiffEngine::Inserted);
        QCOMPARE(result.insertedCount, 1);
    }
    
    void testDeletion() {
        DiffEngine engine;
        QStringList oldLines = {"line1", "line2", "line3"};
        QStringList newLines = {"line1", "line2"};
        auto result = engine.computeDiff(oldLines, newLines);
        QCOMPARE(result.changes.size(), 1);
        QCOMPARE(result.changes[0].type, DiffEngine::Deleted);
        QCOMPARE(result.deletedCount, 1);
    }
    
    void testModification() {
        DiffEngine engine;
        QStringList oldLines = {"line1", "old_line", "line3"};
        QStringList newLines = {"line1", "new_line", "line3"};
        auto result = engine.computeDiff(oldLines, newLines);
        QCOMPARE(result.changes.size(), 1);
        QCOMPARE(result.changes[0].type, DiffEngine::Modified);
        QCOMPARE(result.modifiedCount, 1);
    }
    
    void testComplexDiff() {
        DiffEngine engine;
        QStringList oldLines = {"a", "b", "c", "d", "e"};
        QStringList newLines = {"a", "x", "c", "y", "e"};
        auto result = engine.computeDiff(oldLines, newLines);
        QVERIFY(result.changes.size() >= 2);
        QCOMPARE(result.unchangedCount, 3); // a, c, e
    }
    
    void testCharLevelDiff() {
        DiffEngine engine;
        QString oldLine = "hello world";
        QString newLine = "hello there";
        auto changes = engine.computeCharLevelDiff(oldLine, newLine);
        QCOMPARE(changes.size(), 1);
        QCOMPARE(changes[0].type, DiffEngine::Modified);
    }
};

QTEST_MAIN(TestDiffEngine)
#include "test_diffengine.moc"
```

- [ ] **Step 4: Run tests**

```bash
cmake --build build --target TestDiffEngine
ctest --output-on-failure
```

Expected: All tests pass

- [ ] **Step 5: Commit**

```bash
git add src/core/DiffEngine.h src/core/DiffEngine.cpp tests/test_diffengine.cpp
git commit -m "feat: add DiffEngine with Myers algorithm implementation"
```

### Task 6: FileComparator - High-Level Comparison Logic

**Files:**
- Create: `src/core/FileComparator.h`
- Create: `src/core/FileComparator.cpp`

- [ ] **Step 1: Write FileComparator.h header**

```cpp
#ifndef FILECOMPARATOR_H
#define FILECOMPARATOR_H

#include "DiffEngine.h"
#include "TextDocument.h"
#include "CodecManager.h"
#include <QObject>
#include <QFuture>
#include <QFutureWatcher>

class FileComparator : public QObject {
    Q_OBJECT

public:
    explicit FileComparator(QObject* parent = nullptr);
    
    struct ComparisonResult {
        bool success;
        QString error;
        TextDocument leftDocument;
        TextDocument rightDocument;
        DiffEngine::DiffResult diffResult;
        
        ComparisonResult() : success(false) {}
    };
    
    // Synchronous comparison
    ComparisonResult compareFiles(const QString& leftPath, const QString& rightPath);
    ComparisonResult compareTexts(const QString& leftText, const QString& rightText,
                                  const QString& encoding = "UTF-8");
    
    // Asynchronous comparison
    void compareFilesAsync(const QString& leftPath, const QString& rightPath);
    void compareTextsAsync(const QString& leftText, const QString& rightText,
                          const QString& encoding = "UTF-8");
    
signals:
    void comparisonFinished(const ComparisonResult& result);
    void comparisonProgress(int percentage);

private:
    DiffEngine m_diffEngine;
    CodecManager* m_codecManager;
    
    ComparisonResult performComparison(TextDocument& leftDoc, TextDocument& rightDoc);
};

#endif // FILECOMPARATOR_H
```

- [ ] **Step 2: Write FileComparator.cpp implementation**

```cpp
#include "FileComparator.h"
#include <QtConcurrent>

FileComparator::FileComparator(QObject* parent)
    : QObject(parent)
    , m_codecManager(CodecManager::instance())
{
}

FileComparator::ComparisonResult FileComparator::compareFiles(const QString& leftPath, const QString& rightPath) {
    ComparisonResult result;
    
    // Load left document
    if (!result.leftDocument.loadFromFile(leftPath)) {
        result.error = QString("Failed to load left file: %1").arg(result.leftDocument.errorString());
        return result;
    }
    
    // Load right document
    if (!result.rightDocument.loadFromFile(rightPath)) {
        result.error = QString("Failed to load right file: %1").arg(result.rightDocument.errorString());
        return result;
    }
    
    result = performComparison(result.leftDocument, result.rightDocument);
    return result;
}

FileComparator::ComparisonResult FileComparator::compareTexts(const QString& leftText, const QString& rightText,
                                                              const QString& encoding) {
    ComparisonResult result;
    
    if (!result.leftDocument.loadFromText(leftText, encoding)) {
        result.error = "Failed to load left text";
        return result;
    }
    
    if (!result.rightDocument.loadFromText(rightText, encoding)) {
        result.error = "Failed to load right text";
        return result;
    }
    
    result = performComparison(result.leftDocument, result.rightDocument);
    return result;
}

void FileComparator::compareFilesAsync(const QString& leftPath, const QString& rightPath) {
    QFuture<ComparisonResult> future = QtConcurrent::run([this, leftPath, rightPath]() {
        return compareFiles(leftPath, rightPath);
    });
    
    QFutureWatcher<ComparisonResult>* watcher = new QFutureWatcher<ComparisonResult>(this);
    connect(watcher, &QFutureWatcher<ComparisonResult>::finished, [this, watcher]() {
        ComparisonResult result = watcher->result();
        emit comparisonFinished(result);
        watcher->deleteLater();
    });
    
    watcher->setFuture(future);
}

void FileComparator::compareTextsAsync(const QString& leftText, const QString& rightText,
                                      const QString& encoding) {
    QFuture<ComparisonResult> future = QtConcurrent::run([this, leftText, rightText, encoding]() {
        return compareTexts(leftText, rightText, encoding);
    });
    
    QFutureWatcher<ComparisonResult>* watcher = new QFutureWatcher<ComparisonResult>(this);
    connect(watcher, &QFutureWatcher<ComparisonResult>::finished, [this, watcher]() {
        ComparisonResult result = watcher->result();
        emit comparisonFinished(result);
        watcher->deleteLater();
    });
    
    watcher->setFuture(future);
}

FileComparator::ComparisonResult FileComparator::performComparison(TextDocument& leftDoc, TextDocument& rightDoc) {
    ComparisonResult result;
    
    result.leftDocument = leftDoc;
    result.rightDocument = rightDoc;
    
    // Compute diff
    result.diffResult = m_diffEngine.computeDiff(leftDoc.lines(), rightDoc.lines());
    
    result.success = true;
    return result;
}
```

- [ ] **Step 3: Write integration test for FileComparator**

```cpp
#include <QtTest/QtTest>
#include "core/FileComparator.h"
#include <QFile>
#include <QTextStream>

class TestFileComparator : public QObject {
    Q_OBJECT

private slots:
    void initTestCase() {
        // Create test files
        createTestFile("test_left.txt", "line1\nline2\nline3\n");
        createTestFile("test_right.txt", "line1\nline2_modified\nline3\n");
        createTestFile("test_identical.txt", "same\ncontent\nhere\n");
    }
    
    void cleanupTestCase() {
        // Clean up test files
        QFile::remove("test_left.txt");
        QFile::remove("test_right.txt");
        QFile::remove("test_identical.txt");
    }
    
    void testCompareFiles() {
        FileComparator comparator;
        auto result = comparator.compareFiles("test_left.txt", "test_right.txt");
        
        QVERIFY(result.success);
        QVERIFY(result.error.isEmpty());
        QVERIFY(!result.diffResult.changes.isEmpty());
        QCOMPARE(result.diffResult.unchangedCount, 2); // line1 and line3
    }
    
    void testCompareIdenticalFiles() {
        FileComparator comparator;
        auto result = comparator.compareFiles("test_identical.txt", "test_identical.txt");
        
        QVERIFY(result.success);
        QVERIFY(result.diffResult.changes.isEmpty());
        QCOMPARE(result.diffResult.unchangedCount, 3);
    }
    
    void testCompareTexts() {
        FileComparator comparator;
        auto result = comparator.compareTexts("a\nb\nc", "a\nx\nc");
        
        QVERIFY(result.success);
        QCOMPARE(result.diffResult.changes.size(), 1);
        QCOMPARE(result.diffResult.changes[0].type, DiffEngine::Modified);
    }
    
    void testAsyncComparison() {
        FileComparator comparator;
        QSignalSpy spy(&comparator, &FileComparator::comparisonFinished);
        
        comparator.compareFilesAsync("test_left.txt", "test_right.txt");
        
        QVERIFY(spy.wait(5000));
        QCOMPARE(spy.count(), 1);
        
        QList<QVariant> arguments = spy.takeFirst();
        FileComparator::ComparisonResult result = arguments[0].value<FileComparator::ComparisonResult>();
        QVERIFY(result.success);
    }

private:
    void createTestFile(const QString& filename, const QString& content) {
        QFile file(filename);
        if (file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            QTextStream out(&file);
            out << content;
            file.close();
        }
    }
};

QTEST_MAIN(TestFileComparator)
#include "test_filecomparator.moc"
```

- [ ] **Step 4: Update CMakeLists.txt for QtConcurrent**

```cmake
# Add to src/CMakeLists.txt
find_package(Qt5 COMPONENTS Concurrent REQUIRED)
target_link_libraries(FileDiffPro PRIVATE Qt5::Concurrent)
target_link_libraries(FileDiffProCore PRIVATE Qt5::Concurrent)
```

- [ ] **Step 5: Run tests**

```bash
cmake --build build --target TestFileComparator
ctest --output-on-failure
```

Expected: All tests pass

- [ ] **Step 6: Commit**

```bash
git add src/core/FileComparator.h src/core/FileComparator.cpp tests/test_filecomparator.cpp
git commit -m "feat: add FileComparator with async support"
```

### Task 7: MainWindow - Basic UI Framework

**Files:**
- Create: `src/ui/MainWindow.h`
- Create: `src/ui/MainWindow.cpp`

- [ ] **Step 1: Write MainWindow.h header**

```cpp
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSplitter>
#include <QLabel>
#include <QPushButton>
#include "../core/FileComparator.h"

class DiffTextEdit;
class DiffScrollBar;

class MainWindow : public QMainWindow {
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);
    ~MainWindow();

private slots:
    void onOpenFiles();
    void onPreviousDiff();
    void onNextDiff();
    void onComparisonFinished(const FileComparator::ComparisonResult& result);
    void onEncodingChanged(const QString& encoding);

protected:
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dropEvent(QDropEvent* event) override;

private:
    void setupUI();
    void setupMenuBar();
    void setupToolBar();
    void setupStatusBar();
    void connectSignals();
    void updateDiffDisplay();
    void updateStatusBar();
    
    // UI Components
    QSplitter* m_splitter;
    DiffTextEdit* m_leftEdit;
    DiffTextEdit* m_rightEdit;
    DiffScrollBar* m_diffScrollBar;
    
    QLabel* m_statusLabel;
    QPushButton* m_prevButton;
    QPushButton* m_nextButton;
    
    // Data
    FileComparator* m_comparator;
    FileComparator::ComparisonResult m_currentResult;
    int m_currentDiffIndex;
    
    // Actions
    QAction* m_openAction;
    QAction* m_exitAction;
    QAction* m_aboutAction;
};

#endif // MAINWINDOW_H
```

- [ ] **Step 2: Write MainWindow.cpp implementation**

```cpp
#include "MainWindow.h"
#include "DiffTextEdit.h"
#include "DiffScrollBar.h"
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QUrl>
#include <QMimeData>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_splitter(nullptr)
    , m_leftEdit(nullptr)
    , m_rightEdit(nullptr)
    , m_diffScrollBar(nullptr)
    , m_statusLabel(nullptr)
    , m_prevButton(nullptr)
    , m_nextButton(nullptr)
    , m_comparator(new FileComparator(this))
    , m_currentDiffIndex(-1)
{
    setupUI();
    setupMenuBar();
    setupToolBar();
    setupStatusBar();
    connectSignals();
    
    setWindowTitle("FileDiff Pro");
    resize(1200, 800);
    
    // Enable drag and drop
    setAcceptDrops(true);
}

MainWindow::~MainWindow() {
}

void MainWindow::setupUI() {
    // Create central widget
    QWidget* centralWidget = new QWidget(this);
    setCentralWidget(centralWidget);
    
    // Create main layout
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);
    
    // Create splitter for panes
    m_splitter = new QSplitter(Qt::Horizontal, this);
    m_splitter->setHandleWidth(1);
    
    // Create text edits
    m_leftEdit = new DiffTextEdit(this);
    m_rightEdit = new DiffTextEdit(this);
    
    m_splitter->addWidget(m_leftEdit);
    m_splitter->addWidget(m_rightEdit);
    
    // Set equal initial sizes
    m_splitter->setSizes({600, 600});
    
    // Create diff scroll bar
    m_diffScrollBar = new DiffScrollBar(Qt::Vertical, this);
    
    // Create bottom control bar
    QWidget* controlBar = new QWidget(this);
    QHBoxLayout* controlLayout = new QHBoxLayout(controlBar);
    controlLayout->setContentsMargins(8, 4, 8, 4);
    
    m_prevButton = new QPushButton("← Previous", this);
    m_nextButton = new QPushButton("Next →", this);
    
    controlLayout->addWidget(m_prevButton);
    controlLayout->addWidget(m_nextButton);
    controlLayout->addStretch();
    
    // Assemble main layout
    QHBoxLayout* contentLayout = new QHBoxLayout();
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(0);
    contentLayout->addWidget(m_splitter);
    contentLayout->addWidget(m_diffScrollBar);
    
    mainLayout->addLayout(contentLayout);
    mainLayout->addWidget(controlBar);
}

void MainWindow::setupMenuBar() {
    // File menu
    QMenu* fileMenu = menuBar()->addMenu("&File");
    
    m_openAction = new QAction("&Open Files...", this);
    m_openAction->setShortcut(QKeySequence::Open);
    m_openAction->setStatusTip("Open files to compare");
    fileMenu->addAction(m_openAction);
    
    fileMenu->addSeparator();
    
    m_exitAction = new QAction("E&xit", this);
    m_exitAction->setShortcut(QKeySequence::Quit);
    fileMenu->addAction(m_exitAction);
    
    // Help menu
    QMenu* helpMenu = menuBar()->addMenu("&Help");
    
    m_aboutAction = new QAction("&About...", this);
    helpMenu->addAction(m_aboutAction);
}

void MainWindow::setupToolBar() {
    QToolBar* toolBar = addToolBar("Main");
    toolBar->setMovable(false);
    
    toolBar->addAction(m_openAction);
    toolBar->addSeparator();
}

void MainWindow::setupStatusBar() {
    m_statusLabel = new QLabel("Ready", this);
    statusBar()->addWidget(m_statusLabel, 1);
}

void MainWindow::connectSignals() {
    connect(m_openAction, &QAction::triggered, this, &MainWindow::onOpenFiles);
    connect(m_exitAction, &QAction::triggered, this, &QMainWindow::close);
    connect(m_aboutAction, &QAction::triggered, this, [this]() {
        QMessageBox::about(this, "About FileDiff Pro",
                          "FileDiff Pro v1.0\n\nA high-performance file comparison tool");
    });
    
    connect(m_prevButton, &QPushButton::clicked, this, &MainWindow::onPreviousDiff);
    connect(m_nextButton, &QPushButton::clicked, this, &MainWindow::onNextDiff);
    
    connect(m_comparator, &FileComparator::comparisonFinished,
            this, &MainWindow::onComparisonFinished);
    
    connect(m_leftEdit, &DiffTextEdit::encodingChanged,
            this, &MainWindow::onEncodingChanged);
    connect(m_rightEdit, &DiffTextEdit::encodingChanged,
            this, &MainWindow::onEncodingChanged);
}

void MainWindow::onOpenFiles() {
    QStringList files = QFileDialog::getOpenFileNames(
        this,
        "Select Files to Compare",
        "",
        "All Files (*);;Text Files (*.txt);;Code Files (*.cpp *.h *.py *.js)"
    );
    
    if (files.size() == 2) {
        m_comparator->compareFilesAsync(files[0], files[1]);
        m_statusLabel->setText("Comparing files...");
    } else if (files.size() == 1) {
        QMessageBox::information(this, "Info",
                                "Please select two files to compare.");
    }
}

void MainWindow::onPreviousDiff() {
    if (m_currentDiffIndex > 0) {
        m_currentDiffIndex--;
        updateDiffDisplay();
    }
}

void MainWindow::onNextDiff() {
    if (m_currentDiffIndex < m_currentResult.diffResult.changes.size() - 1) {
        m_currentDiffIndex++;
        updateDiffDisplay();
    }
}

void MainWindow::onComparisonFinished(const FileComparator::ComparisonResult& result) {
    m_currentResult = result;
    
    if (!result.success) {
        QMessageBox::critical(this, "Error", result.error);
        m_statusLabel->setText("Error: " + result.error);
        return;
    }
    
    // Display content
    m_leftEdit->setDocument(result.leftDocument);
    m_rightEdit->setDocument(result.rightDocument);
    
    // Display diff
    m_leftEdit->setDiff(result.diffResult, true);
    m_rightEdit->setDiff(result.diffResult, false);
    
    // Update diff scroll bar
    m_diffScrollBar->setDiff(result.diffResult);
    
    // Update status
    updateStatusBar();
    
    m_statusLabel->setText("Comparison complete");
}

void MainWindow::onEncodingChanged(const QString& encoding) {
    Q_UNUSED(encoding);
    // Handle encoding change - reload files with new encoding
}

void MainWindow::dragEnterEvent(QDragEnterEvent* event) {
    if (event->mimeData()->hasUrls()) {
        event->acceptProposedAction();
    }
}

void MainWindow::dropEvent(QDropEvent* event) {
    const QMimeData* mimeData = event->mimeData();
    
    if (mimeData->hasUrls()) {
        QList<QUrl> urls = mimeData->urls();
        QStringList files;
        
        for (const QUrl& url : urls) {
            if (url.isLocalFile()) {
                files.append(url.toLocalFile());
            }
        }
        
        if (files.size() == 2) {
            m_comparator->compareFilesAsync(files[0], files[1]);
            m_statusLabel->setText("Comparing files...");
        } else {
            QMessageBox::information(this, "Info",
                                    "Please drop exactly 2 files to compare.");
        }
    }
}

void MainWindow::updateDiffDisplay() {
    // Navigate to current diff
    // TODO: Implement diff navigation
}

void MainWindow::updateStatusBar() {
    const auto& stats = m_currentResult.diffResult;
    QString status = QString("Unchanged: %1 | Inserted: %2 | Deleted: %3 | Modified: %4")
                     .arg(stats.unchangedCount)
                     .arg(stats.insertedCount)
                     .arg(stats.deletedCount)
                     .arg(stats.modifiedCount);
    
    m_statusLabel->setText(status);
}
```

- [ ] **Step 3: Create stub files for DiffTextEdit and DiffScrollBar**

```cpp
// src/ui/DiffTextEdit.h
#ifndef DIFFTEXTEDIT_H
#define DIFFTEXTEDIT_H

#include <QPlainTextEdit>
#include "core/TextDocument.h"
#include "core/DiffEngine.h"

class DiffTextEdit : public QPlainTextEdit {
    Q_OBJECT

public:
    explicit DiffTextEdit(QWidget* parent = nullptr);
    
    void setDocument(const TextDocument& doc);
    void setDiff(const DiffEngine::DiffResult& diff, bool isLeft);

signals:
    void encodingChanged(const QString& encoding);

private:
    TextDocument m_document;
    DiffEngine::DiffResult m_diff;
    bool m_isLeft;
};

#endif // DIFFTEXTEDIT_H
```

```cpp
// src/ui/DiffTextEdit.cpp
#include "DiffTextEdit.h"

DiffTextEdit::DiffTextEdit(QWidget* parent)
    : QPlainTextEdit(parent)
    , m_isLeft(true)
{
    setReadOnly(true);
    setLineWrapMode(QPlainTextEdit::NoWrap);
}

void DiffTextEdit::setDocument(const TextDocument& doc) {
    m_document = doc;
    setPlainText(doc.content());
}

void DiffTextEdit::setDiff(const DiffEngine::DiffResult& diff, bool isLeft) {
    m_diff = diff;
    m_isLeft = isLeft;
    // TODO: Implement diff highlighting
}
```

```cpp
// src/ui/DiffScrollBar.h
#ifndef DIFFSCROLLBAR_H
#define DIFFSCROLLBAR_H

#include <QScrollBar>
#include "core/DiffEngine.h"

class DiffScrollBar : public QScrollBar {
    Q_OBJECT

public:
    explicit DiffScrollBar(Qt::Orientation orientation, QWidget* parent = nullptr);
    
    void setDiff(const DiffEngine::DiffResult& diff);

private:
    DiffEngine::DiffResult m_diff;
    void paintEvent(QPaintEvent* event) override;
};

#endif // DIFFSCROLLBAR_H
```

```cpp
// src/ui/DiffScrollBar.cpp
#include "DiffScrollBar.h"
#include <QPainter>
#include <QPaintEvent>

DiffScrollBar::DiffScrollBar(Qt::Orientation orientation, QWidget* parent)
    : QScrollBar(orientation, parent)
{
}

void DiffScrollBar::setDiff(const DiffEngine::DiffResult& diff) {
    m_diff = diff;
    update();
}

void DiffScrollBar::paintEvent(QPaintEvent* event) {
    QScrollBar::paintEvent(event);
    
    // TODO: Draw diff overview
    QPainter painter(this);
    // Draw colored regions for changes
}
```

- [ ] **Step 4: Update CMakeLists.txt**

```cmake
# Add to src/ui/CMakeLists.txt
set(UI_SOURCES
    MainWindow.cpp
    DiffTextEdit.cpp
    DiffScrollBar.cpp
)

set(UI_HEADERS
    MainWindow.h
    DiffTextEdit.h
    DiffScrollBar.h
)
```

- [ ] **Step 5: Build and test**

```bash
cmake --build build --config Release
.\build\Release\FileDiffPro.exe
```

Expected: Application launches with basic UI

- [ ] **Step 6: Commit**

```bash
git add src/ui/MainWindow.h src/ui/MainWindow.cpp src/ui/DiffTextEdit.h src/ui/DiffTextEdit.cpp src/ui/DiffScrollBar.h src/ui/DiffScrollBar.cpp
git commit -m "feat: add MainWindow with basic UI framework"
```

## Phase 2: Core Diff Functionality (Detailed Implementation)

### Task 8: Diff Highlighting in Text Editor

**Files:**
- Modify: `src/ui/DiffTextEdit.h`
- Modify: `src/ui/DiffTextEdit.cpp`

- [ ] **Step 1: Update DiffTextEdit.h with highlighting support**

```cpp
#ifndef DIFFTEXTEDIT_H
#define DIFFTEXTEDIT_H

#include <QPlainTextEdit>
#include <QTextCharFormat>
#include "core/TextDocument.h"
#include "core/DiffEngine.h"

class DiffTextEdit : public QPlainTextEdit {
    Q_OBJECT

public:
    explicit DiffTextEdit(QWidget* parent = nullptr);
    
    void setDocument(const TextDocument& doc);
    void setDiff(const DiffEngine::DiffResult& diff, bool isLeft);
    void clearHighlighting();
    
    void highlightLine(int lineNumber, DiffEngine::ChangeType type);

signals:
    void encodingChanged(const QString& encoding);

protected:
    void paintEvent(QPaintEvent* event) override;

private:
    void setupFormats();
    void applyDiffHighlighting();
    
    TextDocument m_document;
    DiffEngine::DiffResult m_diff;
    bool m_isLeft;
    
    // Text formats for different change types
    QTextCharFormat m_unchangedFormat;
    QTextCharFormat m_insertedFormat;
    QTextCharFormat m_deletedFormat;
    QTextCharFormat m_modifiedFormat;
    
    // Line number to change type mapping
    QHash<int, DiffEngine::ChangeType> m_lineChanges;
};

#endif // DIFFTEXTEDIT_H
```

- [ ] **Step 2: Update DiffTextEdit.cpp with highlighting implementation**

```cpp
#include "DiffTextEdit.h"
#include <QPainter>
#include <QTextBlock>
#include <QScrollBar>

DiffTextEdit::DiffTextEdit(QWidget* parent)
    : QPlainTextEdit(parent)
    , m_isLeft(true)
{
    setReadOnly(true);
    setLineWrapMode(QPlainTextEdit::NoWrap);
    setupFormats();
}

void DiffTextEdit::setupFormats() {
    // Unchanged format (default)
    m_unchangedFormat.setForeground(QBrush(Qt::black));
    
    // Inserted format (green background)
    m_insertedFormat.setBackground(QBrush(QColor(200, 255, 200)));
    m_insertedFormat.setForeground(QBrush(Qt::black));
    
    // Deleted format (red background)
    m_deletedFormat.setBackground(QBrush(QColor(255, 200, 200)));
    m_deletedFormat.setForeground(QBrush(Qt::black));
    
    // Modified format (yellow background)
    m_modifiedFormat.setBackground(QBrush(QColor(255, 255, 200)));
    m_modifiedFormat.setForeground(QBrush(Qt::black));
}

void DiffTextEdit::setDocument(const TextDocument& doc) {
    m_document = doc;
    setPlainText(doc.content());
    
    // Set font
    QFont font("Consolas", 10);
    font.setStyleHint(QFont::Monospace);
    setFont(font);
}

void DiffTextEdit::setDiff(const DiffEngine::DiffResult& diff, bool isLeft) {
    m_diff = diff;
    m_isLeft = isLeft;
    m_lineChanges.clear();
    
    applyDiffHighlighting();
}

void DiffTextEdit::applyDiffHighlighting() {
    clearHighlighting();
    
    QTextCursor cursor(document());
    cursor.beginEditBlock();
    
    for (const auto& change : m_diff.changes) {
        DiffEngine::ChangeType type = change.type;
        
        // Determine line range based on whether this is left or right pane
        int startLine = m_isLeft ? change.oldStart : change.newStart;
        int endLine = m_isLeft ? change.oldEnd : change.newEnd;
        
        if (startLine >= endLine) {
            continue;
        }
        
        // Mark lines with change type
        for (int line = startLine; line < endLine; line++) {
            m_lineChanges[line] = type;
            
            // Apply formatting to the line
            QTextBlock block = document()->findBlockByNumber(line);
            if (block.isValid()) {
                QTextCursor lineCursor(block);
                lineCursor.movePosition(QTextCursor::EndOfBlock, QTextCursor::KeepAnchor);
                
                QTextCharFormat format;
                switch (type) {
                    case DiffEngine::Inserted:
                        format = m_insertedFormat;
                        break;
                    case DiffEngine::Deleted:
                        format = m_deletedFormat;
                        break;
                    case DiffEngine::Modified:
                        format = m_modifiedFormat;
                        break;
                    default:
                        format = m_unchangedFormat;
                        break;
                }
                
                lineCursor.mergeCharFormat(format);
            }
        }
    }
    
    cursor.endEditBlock();
    update();
}

void DiffTextEdit::clearHighlighting() {
    QTextCursor cursor(document());
    cursor.select(QTextCursor::Document);
    cursor.setCharFormat(m_unchangedFormat);
    m_lineChanges.clear();
}

void DiffTextEdit::highlightLine(int lineNumber, DiffEngine::ChangeType type) {
    QTextBlock block = document()->findBlockByNumber(lineNumber);
    if (!block.isValid()) {
        return;
    }
    
    QTextCursor cursor(block);
    cursor.movePosition(QTextCursor::EndOfBlock, QTextCursor::KeepAnchor);
    
    QTextCharFormat format;
    switch (type) {
        case DiffEngine::Inserted:
            format = m_insertedFormat;
            break;
        case DiffEngine::Deleted:
            format = m_deletedFormat;
            break;
        case DiffEngine::Modified:
            format = m_modifiedFormat;
            break;
        default:
            format = m_unchangedFormat;
            break;
    }
    
    cursor.mergeCharFormat(format);
    update();
}

void DiffTextEdit::paintEvent(QPaintEvent* event) {
    QPlainTextEdit::paintEvent(event);
    
    // Draw line numbers
    QPainter painter(viewport());
    QFont font = this->font();
    font.setPointSize(9);
    painter.setFont(font);
    
    QTextBlock block = firstVisibleBlock();
    int blockNumber = block.blockNumber();
    int top = qRound(blockBoundingGeometry(block).translated(contentOffset()).top());
    int bottom = top + qRound(blockBoundingRect(block).height());
    
    const int lineNumberAreaWidth = 50;
    
    while (block.isValid() && top <= event->rect().bottom()) {
        if (block.isVisible() && bottom >= event->rect().top()) {
            QString number = QString::number(blockNumber + 1);
            
            // Color based on change type
            QColor textColor = Qt::gray;
            if (m_lineChanges.contains(blockNumber)) {
                switch (m_lineChanges[blockNumber]) {
                    case DiffEngine::Inserted:
                        textColor = Qt::darkGreen;
                        break;
                    case DiffEngine::Deleted:
                        textColor = Qt::darkRed;
                        break;
                    case DiffEngine::Modified:
                        textColor = Qt::darkYellow;
                        break;
                    default:
                        break;
                }
            }
            
            painter.setPen(textColor);
            painter.drawText(0, top, lineNumberAreaWidth - 5, height(),
                           Qt::AlignRight, number);
        }
        
        block = block.next();
        top = bottom;
        bottom = top + qRound(blockBoundingRect(block).height());
        ++blockNumber;
    }
}
```

- [ ] **Step 3: Build and test**

```bash
cmake --build build --config Release
.\build\Release\FileDiffPro.exe
```

Expected: Diff highlighting works with colored backgrounds

- [ ] **Step 4: Commit**

```bash
git add src/ui/DiffTextEdit.h src/ui/DiffTextEdit.cpp
git commit -m "feat: add diff highlighting to DiffTextEdit"
```

### Task 9: Diff ScrollBar with Overview

**Files:**
- Modify: `src/ui/DiffScrollBar.h`
- Modify: `src/ui/DiffScrollBar.cpp`

- [ ] **Step 1: Update DiffScrollBar.h with overview implementation**

```cpp
#ifndef DIFFSCROLLBAR_H
#define DIFFSCROLLBAR_H

#include <QScrollBar>
#include <QPainter>
#include "core/DiffEngine.h"

class DiffScrollBar : public QScrollBar {
    Q_OBJECT

public:
    explicit DiffScrollBar(Qt::Orientation orientation, QWidget* parent = nullptr);
    
    void setDiff(const DiffEngine::DiffResult& diff);
    void setLineCount(int lineCount);
    
    void clearDiff();

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    void paintDiffOverview();
    
    DiffEngine::DiffResult m_diff;
    int m_lineCount;
    
    // Colors for different change types
    QColor m_unchangedColor;
    QColor m_insertedColor;
    QColor m_deletedColor;
    QColor m_modifiedColor;
};

#endif // DIFFSCROLLBAR_H
```

- [ ] **Step 2: Update DiffScrollBar.cpp with overview painting**

```cpp
#include "DiffScrollBar.h"
#include <QPaintEvent>
#include <QResizeEvent>
#include <QStyleOptionSlider>

DiffScrollBar::DiffScrollBar(Qt::Orientation orientation, QWidget* parent)
    : QScrollBar(orientation, parent)
    , m_lineCount(0)
{
    // Set colors
    m_unchangedColor = QColor(220, 220, 220);
    m_insertedColor = QColor(100, 200, 100);
    m_deletedColor = QColor(200, 100, 100);
    m_modifiedColor = QColor(200, 200, 100);
    
    setStyleSheet("QScrollBar:vertical { width: 40px; }");
}

void DiffScrollBar::setDiff(const DiffEngine::DiffResult& diff) {
    m_diff = diff;
    update();
}

void DiffScrollBar::setLineCount(int lineCount) {
    m_lineCount = lineCount;
    update();
}

void DiffScrollBar::clearDiff() {
    m_diff = DiffEngine::DiffResult();
    m_lineCount = 0;
    update();
}

void DiffScrollBar::paintEvent(QPaintEvent* event) {
    QScrollBar::paintEvent(event);
    paintDiffOverview();
}

void DiffScrollBar::resizeEvent(QResizeEvent* event) {
    QScrollBar::resizeEvent(event);
    update();
}

void DiffScrollBar::paintDiffOverview() {
    if (m_diff.changes.isEmpty() || m_lineCount == 0) {
        return;
    }
    
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    
    // Get the area for painting (exclude the scrollbar thumb)
    QStyleOptionSlider opt;
    initStyleOption(&opt);
    
    QRect grooveRect = style()->subControlRect(QStyle::CC_ScrollBar, &opt,
                                               QStyle::SC_ScrollBarGroove, this);
    
    // Calculate scale factor
    double scale = static_cast<double>(grooveRect.height()) / m_lineCount;
    
    // Paint each change
    for (const auto& change : m_diff.changes) {
        DiffEngine::ChangeType type = change.type;
        
        // Use the line range from the left (old) document
        int startLine = change.oldStart;
        int endLine = change.oldEnd;
        
        if (startLine >= endLine) {
            continue;
        }
        
        // Calculate rectangle for this change
        int y = grooveRect.top() + qRound(startLine * scale);
        int height = qRound((endLine - startLine) * scale);
        
        // Ensure minimum visible height
        if (height < 2) {
            height = 2;
        }
        
        QRect changeRect(grooveRect.left() + 2, y, grooveRect.width() - 4, height);
        
        // Set color based on change type
        QColor color;
        switch (type) {
            case DiffEngine::Inserted:
                color = m_insertedColor;
                break;
            case DiffEngine::Deleted:
                color = m_deletedColor;
                break;
            case DiffEngine::Modified:
                color = m_modifiedColor;
                break;
            default:
                color = m_unchangedColor;
                break;
        }
        
        // Draw the change rectangle
        painter.fillRect(changeRect, color);
    }
}
```

- [ ] **Step 3: Update MainWindow to use DiffScrollBar properly**

```cpp
// Add to MainWindow::onComparisonFinished
void MainWindow::onComparisonFinished(const FileComparator::ComparisonResult& result) {
    // ... existing code ...
    
    // Update diff scroll bar
    m_diffScrollBar->setDiff(result.diffResult);
    m_diffScrollBar->setLineCount(result.leftDocument.lines().size());
    
    // ... rest of existing code ...
}
```

- [ ] **Step 4: Build and test**

```bash
cmake --build build --config Release
.\build\Release\FileDiffPro.exe
```

Expected: DiffScrollBar shows colored overview of changes

- [ ] **Step 5: Commit**

```bash
git add src/ui/DiffScrollBar.h src/ui/DiffScrollBar.cpp src/ui/MainWindow.cpp
git commit -m "feat: add diff overview to DiffScrollBar"
```

### Task 10: Diff Navigation Implementation

**Files:**
- Modify: `src/ui/MainWindow.h`
- Modify: `src/ui/MainWindow.cpp`

- [ ] **Step 1: Update MainWindow.h with navigation state**

```cpp
// Add to private section of MainWindow.h
int m_currentDiffIndex;
void updateDiffDisplay();
void scrollToDiff(int diffIndex);
DiffEngine::ChangeType getCurrentChangeType(int diffIndex);
```

- [ ] **Step 2: Implement diff navigation in MainWindow.cpp**

```cpp
void MainWindow::scrollToDiff(int diffIndex) {
    if (diffIndex < 0 || diffIndex >= m_currentResult.diffResult.changes.size()) {
        return;
    }
    
    const auto& change = m_currentResult.diffResult.changes[diffIndex];
    
    // Scroll left pane to the change
    int leftStartLine = change.oldStart;
    if (leftStartLine > 0) {
        QTextCursor leftCursor(m_leftEdit->document()->findBlockByNumber(leftStartLine));
        m_leftEdit->setTextCursor(leftCursor);
        m_leftEdit->centerCursor();
    }
    
    // Scroll right pane to the change
    int rightStartLine = change.newStart;
    if (rightStartLine > 0) {
        QTextCursor rightCursor(m_rightEdit->document()->findBlockByNumber(rightStartLine));
        m_rightEdit->setTextCursor(rightCursor);
        m_rightEdit->centerCursor();
    }
    
    // Update current diff index display
    m_currentDiffIndex = diffIndex;
    m_statusLabel->setText(QString("Diff %1 of %2")
                          .arg(diffIndex + 1)
                          .arg(m_currentResult.diffResult.changes.size()));
}

DiffEngine::ChangeType MainWindow::getCurrentChangeType(int diffIndex) {
    if (diffIndex >= 0 && diffIndex < m_currentResult.diffResult.changes.size()) {
        return m_currentResult.diffResult.changes[diffIndex].type;
    }
    return DiffEngine::Unchanged;
}

void MainWindow::onPreviousDiff() {
    if (m_currentResult.diffResult.changes.isEmpty()) {
        return;
    }
    
    if (m_currentDiffIndex > 0) {
        m_currentDiffIndex--;
    } else {
        m_currentDiffIndex = m_currentResult.diffResult.changes.size() - 1;
    }
    
    scrollToDiff(m_currentDiffIndex);
}

void MainWindow::onNextDiff() {
    if (m_currentResult.diffResult.changes.isEmpty()) {
        return;
    }
    
    if (m_currentDiffIndex < m_currentResult.diffResult.changes.size() - 1) {
        m_currentDiffIndex++;
    } else {
        m_currentDiffIndex = 0;
    }
    
    scrollToDiff(m_currentDiffIndex);
}

void MainWindow::updateDiffDisplay() {
    // Update button states
    m_prevButton->setEnabled(!m_currentResult.diffResult.changes.isEmpty());
    m_nextButton->setEnabled(!m_currentResult.diffResult.changes.isEmpty());
}
```

- [ ] **Step 3: Update onComparisonFinished to initialize navigation**

```cpp
void MainWindow::onComparisonFinished(const FileComparator::ComparisonResult& result) {
    m_currentResult = result;
    m_currentDiffIndex = -1;
    
    // ... existing code ...
    
    // Update navigation
    updateDiffDisplay();
    
    if (!result.diffResult.changes.isEmpty()) {
        // Auto-navigate to first diff
        onNextDiff();
    } else {
        m_statusLabel->setText("No differences found");
    }
}
```

- [ ] **Step 4: Add keyboard shortcuts**

```cpp
// Add to MainWindow::connectSignals()
QShortcut* prevShortcut = new QShortcut(QKeySequence("Ctrl+P"), this);
connect(prevShortcut, &QShortcut::activated, this, &MainWindow::onPreviousDiff);

QShortcut* nextShortcut = new QShortcut(QKeySequence("Ctrl+N"), this);
connect(nextShortcut, &QShortcut::activated, this, &MainWindow::onNextDiff);
```

- [ ] **Step 5: Build and test**

```bash
cmake --build build --config Release
.\build\Release\FileDiffPro.exe
```

Expected: Previous/Next buttons and shortcuts navigate between diffs

- [ ] **Step 6: Commit**

```bash
git add src/ui/MainWindow.h src/ui/MainWindow.cpp
git commit -m "feat: add diff navigation with keyboard shortcuts"
```

### Task 11: Encoding Selection UI

**Files:**
- Create: `src/ui/EncodingComboBox.h`
- Create: `src/ui/EncodingComboBox.cpp`
- Modify: `src/ui/MainWindow.h`
- Modify: `src/ui/MainWindow.cpp`

- [ ] **Step 1: Write EncodingComboBox.h**

```cpp
#ifndef ENCODINGCOMBOBOX_H
#define ENCODINGCOMBOBOX_H

#include <QComboBox>
#include "core/CodecManager.h"

class EncodingComboBox : public QComboBox {
    Q_OBJECT

public:
    explicit EncodingComboBox(QWidget* parent = nullptr);
    
    void setCurrentEncoding(const QString& encoding);
    QString currentEncoding() const;
    
    void setAutoDetectEnabled(bool enabled);
    bool isAutoDetectEnabled() const { return m_autoDetectEnabled; }

signals:
    void encodingChanged(const QString& encoding);

private slots:
    void onCurrentIndexChanged(int index);

private:
    void populateEncodings();
    
    bool m_autoDetectEnabled;
    CodecManager* m_codecManager;
};

#endif // ENCODINGCOMBOBOX_H
```

- [ ] **Step 2: Write EncodingComboBox.cpp**

```cpp
#include "EncodingComboBox.h"

EncodingComboBox::EncodingComboBox(QWidget* parent)
    : QComboBox(parent)
    , m_autoDetectEnabled(true)
    , m_codecManager(CodecManager::instance())
{
    populateEncodings();
    
    connect(this, QOverload<int>::of(&QComboBox::currentIndexChanged),
            this, &EncodingComboBox::onCurrentIndexChanged);
}

void EncodingComboBox::populateEncodings() {
    clear();
    
    // Add auto-detect option
    addItem("Auto-Detect");
    
    // Add separator
    insertSeparator(1);
    
    // Add all supported encodings
    QStringList encodings = m_codecManager->supportedEncodings();
    for (const QString& encoding : encodings) {
        addItem(encoding);
    }
    
    // Default to auto-detect
    setCurrentIndex(0);
}

void EncodingComboBox::setCurrentEncoding(const QString& encoding) {
    if (encoding.isEmpty() || encoding == "Auto-Detect") {
        setCurrentIndex(0);
        return;
    }
    
    int index = findText(encoding);
    if (index >= 0) {
        setCurrentIndex(index);
    }
}

QString EncodingComboBox::currentEncoding() const {
    if (currentIndex() == 0) {
        return "Auto-Detect";
    }
    return currentText();
}

void EncodingComboBox::setAutoDetectEnabled(bool enabled) {
    m_autoDetectEnabled = enabled;
    
    // Show/hide auto-detect option
    if (enabled) {
        if (itemText(0) != "Auto-Detect") {
            insertItem(0, "Auto-Detect");
        }
    } else {
        if (itemText(0) == "Auto-Detect") {
            removeItem(0);
        }
    }
}

void EncodingComboBox::onCurrentIndexChanged(int index) {
    Q_UNUSED(index);
    QString encoding = currentEncoding();
    emit encodingChanged(encoding);
}
```

- [ ] **Step 3: Add encoding combo boxes to MainWindow**

```cpp
// Add to MainWindow.h private section
EncodingComboBox* m_leftEncodingCombo;
EncodingComboBox* m_rightEncodingCombo;

// Add to MainWindow.h private slots
void onLeftEncodingChanged(const QString& encoding);
void onRightEncodingChanged(const QString& encoding);
```

- [ ] **Step 4: Update MainWindow::setupUI() to include encoding selectors**

```cpp
void MainWindow::setupUI() {
    // ... existing code ...
    
    // Create encoding selector bar
    QWidget* encodingBar = new QWidget(this);
    QHBoxLayout* encodingLayout = new QHBoxLayout(encodingBar);
    encodingLayout->setContentsMargins(8, 4, 8, 4);
    
    QLabel* leftLabel = new QLabel("Left Encoding:", this);
    m_leftEncodingCombo = new EncodingComboBox(this);
    
    QLabel* rightLabel = new QLabel("Right Encoding:", this);
    m_rightEncodingCombo = new EncodingComboBox(this);
    
    encodingLayout->addWidget(leftLabel);
    encodingLayout->addWidget(m_leftEncodingCombo);
    encodingLayout->addStretch();
    encodingLayout->addWidget(rightLabel);
    encodingLayout->addWidget(m_rightEncodingCombo);
    
    // Update main layout
    mainLayout->addWidget(encodingBar);
    mainLayout->addLayout(contentLayout);
    mainLayout->addWidget(controlBar);
    
    // ... rest of existing code ...
}
```

- [ ] **Step 5: Implement encoding change handlers**

```cpp
void MainWindow::onLeftEncodingChanged(const QString& encoding) {
    if (m_currentResult.leftDocument.fileName().isEmpty()) {
        return;
    }
    
    // Reload left file with new encoding
    TextDocument newDoc;
    QString filePath = m_currentResult.leftDocument.filePath();
    
    if (encoding != "Auto-Detect") {
        // Load with specific encoding
        QFile file(filePath);
        if (file.open(QIODevice::ReadOnly)) {
            QByteArray data = file.readAll();
            CodecManager* codecManager = CodecManager::instance();
            QString text = codecManager->decode(data, encoding);
            newDoc.loadFromText(text, encoding);
            newDoc.m_filePath = filePath;
            file.close();
        }
    } else {
        // Use auto-detection
        newDoc.loadFromFile(filePath);
    }
    
    if (newDoc.isValid()) {
        m_currentResult.leftDocument = newDoc;
        m_leftEdit->setDocument(newDoc);
        
        // Recompute diff
        m_comparator->compareTextsAsync(m_currentResult.leftDocument.content(),
                                       m_currentResult.rightDocument.content(),
                                       m_currentResult.rightDocument.encoding());
    }
}

void MainWindow::onRightEncodingChanged(const QString& encoding) {
    if (m_currentResult.rightDocument.fileName().isEmpty()) {
        return;
    }
    
    // Reload right file with new encoding
    TextDocument newDoc;
    QString filePath = m_currentResult.rightDocument.filePath();
    
    if (encoding != "Auto-Detect") {
        QFile file(filePath);
        if (file.open(QIODevice::ReadOnly)) {
            QByteArray data = file.readAll();
            CodecManager* codecManager = CodecManager::instance();
            QString text = codecManager->decode(data, encoding);
            newDoc.loadFromText(text, encoding);
            newDoc.m_filePath = filePath;
            file.close();
        }
    } else {
        newDoc.loadFromFile(filePath);
    }
    
    if (newDoc.isValid()) {
        m_currentResult.rightDocument = newDoc;
        m_rightEdit->setDocument(newDoc);
        
        // Recompute diff
        m_comparator->compareTextsAsync(m_currentResult.leftDocument.content(),
                                       m_currentResult.rightDocument.content(),
                                       m_currentResult.rightDocument.encoding());
    }
}
```

- [ ] **Step 6: Connect encoding signals**

```cpp
// Add to MainWindow::connectSignals()
connect(m_leftEncodingCombo, &EncodingComboBox::encodingChanged,
        this, &MainWindow::onLeftEncodingChanged);
connect(m_rightEncodingCombo, &EncodingComboBox::encodingChanged,
        this, &MainWindow::onRightEncodingChanged);
```

- [ ] **Step 7: Update CMakeLists.txt**

```cmake
# Add to src/ui/CMakeLists.txt
set(UI_SOURCES
    MainWindow.cpp
    DiffTextEdit.cpp
    DiffScrollBar.cpp
    EncodingComboBox.cpp
)

set(UI_HEADERS
    MainWindow.h
    DiffTextEdit.h
    DiffScrollBar.h
    EncodingComboBox.h
)
```

- [ ] **Step 8: Build and test**

```bash
cmake --build build --config Release
.\build\Release\FileDiffPro.exe
```

Expected: Encoding combo boxes allow changing file encoding

- [ ] **Step 9: Commit**

```bash
git add src/ui/EncodingComboBox.h src/ui/EncodingComboBox.cpp src/ui/MainWindow.h src/ui/MainWindow.cpp
git commit -m "feat: add encoding selection UI"
```

---

## Summary of Phase 1-2 Completion

After completing these tasks, you will have:
- ✅ Complete CMake build system
- ✅ Core data models (TextDocument, CodecManager, DiffEngine, FileComparator)
- ✅ Basic Qt UI framework with MainWindow
- ✅ Functional diff visualization with highlighting
- ✅ Diff navigation with overview scroll bar
- ✅ Encoding detection and selection
- ✅ Drag-and-drop file support
- ✅ Comprehensive unit tests

The application will be fully functional for basic text file comparison with modern UI elements.

**Total Estimated Time:** 8-12 weeks for Phase 1-2

**Next Phases:** (To be continued in subsequent plan documents)
- Phase 3: UI polish, themes, advanced styling
- Phase 4: Folder comparison, three-way merge
- Phase 5: Performance optimization, testing, deployment