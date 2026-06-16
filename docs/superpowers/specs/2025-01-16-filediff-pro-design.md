# FileDiff Pro - 设计文档

**日期:** 2025-01-16  
**版本:** 1.0  
**状态:** 设计阶段

## 1. 项目概述

### 1.1 目标
开发一个功能类似Beyond Compare的文件比较软件，专注于Windows平台，提供快速启动和高效的文件差异比较功能。

### 1.2 核心价值主张
- **快速启动** - 启动时间 < 1秒，即时响应
- **现代UI** - 美观的混合模式界面，支持暗色主题
- **完整功能** - 文本比较、文件夹比较、三方合并、多编码支持、拖拽操作
- **高性能** - 优化处理中小型文件（< 10MB），响应时间 < 500ms

### 1.3 目标用户
- 开发者（代码比较、合并）
- 系统管理员（配置文件比较）
- 文档工作者（版本对比）
- 技术爱好者（文件同步、备份）

## 2. 功能需求

### 2.1 核心功能（MVP）
1. **文本文件差异比较**
   - 逐行差异高亮显示
   - 字符级精确差异
   - 行号显示和同步滚动
   - 差异导航（上一个/下一个）
   - 差异统计信息

2. **多编码支持**
   - 支持UTF-8、UTF-16、GBK、GB2312、ISO-8859-1等
   - 自动编码检测
   - 手动编码选择
   - 编码错误处理和恢复

3. **拖拽支持**
   - 拖拽文件到主窗口
   - 拖拽到左右面板
   - 文件夹拖拽支持
   - Shell集成（右键菜单）

4. **文件夹比较**
   - 树形结构显示
   - 文件状态标识（新增、删除、修改）
   - 文件过滤（按名称、扩展名、大小）
   - 批量操作

5. **三方合并**
   - 三窗口显示（基线+两个版本）
   - 冲突高亮和解决
   - 合并预览和编辑
   - 版本控制集成准备

### 2.2 辅助功能
- 语法高亮（支持多种编程语言）
- 查找和替换
- 书签功能
- 导出差异报告
- 最近文件列表
- 配置持久化

## 3. 技术架构

### 3.1 技术栈
- **框架:** Qt 5.14.2+ / Qt 6.x
- **语言:** C++17
- **构建系统:** CMake 3.15+
- **包管理:** vcpkg 或 Conan
- **编译器:** MSVC 2015+ (Windows)

### 3.2 分层架构

```
┌─────────────────────────────────────────┐
│           UI Layer (Qt Widgets)          │
│  MainWindow | DiffView | MergeView | ... │
└─────────────────────────────────────────┘
                    ↓
┌─────────────────────────────────────────┐
│         Business Logic Layer            │
│  DiffEngine | CodecManager | Comparator │
└─────────────────────────────────────────┘
                    ↓
┌─────────────────────────────────────────┐
│           Data Layer                    │
│  FileLoader | Document | Settings | ...  │
└─────────────────────────────────────────┘
```

### 3.3 核心模块

#### 3.3.1 DiffEngine（差异引擎）
**职责:** 计算文本差异
- 实现Myers算法
- Patience diff优化
- 行级和字符级差异
- 差异结果缓存

**接口:**
```cpp
class DiffEngine {
public:
    struct DiffResult {
        struct Change {
            enum Type { Unchanged, Inserted, Deleted, Modified };
            Type type;
            int oldStart;
            int oldEnd;
            int newStart;
            int newEnd;
        };
        QList<Change> changes;
    };
    
    DiffResult computeDiff(const QString& oldText, const QString& newText);
    DiffResult computeCharLevelDiff(const QString& oldLine, const QString& newLine);
};
```

#### 3.3.2 CodecManager（编码管理器）
**职责:** 处理文本编码
- 编码自动检测
- 编码转换
- 错误处理
- 编码缓存

**接口:**
```cpp
class CodecManager {
public:
    struct EncodingDetectionResult {
        QString encoding;
        double confidence;
        QString error;
    };
    
    EncodingDetectionResult detectEncoding(const QByteArray& data);
    QString decode(const QByteArray& data, const QString& encoding);
    QByteArray encode(const QString& text, const QString& encoding);
    QList<QString> supportedEncodings();
};
```

#### 3.3.3 FileComparator（文件比较器）
**职责:** 协调文件比较流程
- 文件加载
- 编码处理
- 差异计算
- 结果缓存

#### 3.3.4 FolderComparator（文件夹比较器）
**职责:** 文件夹差异分析
- 递归遍历
- 文件状态判断
- 过滤和搜索
- 统计信息

## 4. UI设计

### 4.1 主窗口布局
```
┌─────────────────────────────────────────────────┐
│ FileDiff Pro                    [≡] [─] [□] [✕] │
├─────────────────────────────────────────────────┤
│ [📁] [📄] [⚙️] [?]                    [搜索框]  │
├──────────────┬──────────────────────────────────┤
│   Left Panel │         Right Panel              │
│              │                                  │
│  [文件A.txt] │  [文件B.txt]                     │
│              │                                  │
│  1: line1    │  1: line1                        │
│  2: line2    │  2: line2                        │
│  3: old_line │  3: new_line  ← 差异高亮         │
│  4: line4    │  4: line4                        │
│              │                                  │
├──────────────┴──────────────────────────────────┤
│ ← [ Previous ] [ Next ] → | 3 differences found │
└─────────────────────────────────────────────────┘
```

### 4.2 现代化设计元素
- **配色方案:** 
  - 亮色主题：白色背景 + 柔和的蓝色差异色
  - 暗色主题：深灰背景 + 高对比度差异色
- **图标:** Fluent Design风格的矢量图标
- **字体:** 等宽字体用于代码显示（Consolas/Fira Code）
- **动画:** 平滑的差异导航动画
- **布局:** 响应式设计，支持窗口大小调整

### 4.3 关键UI组件
- `DiffTextEdit` - 支持差异显示的文本编辑器
- `DiffScrollBar` - 显示差异概览的滚动条
- `EncodingComboBox` - 编码选择下拉框
- `StatusBar` - 显示文件信息和差异统计

## 5. 性能优化策略

### 5.1 启动优化
- 延迟加载非核心模块
- 预加载常用编码
- 最小化依赖库
- 异步初始化

### 5.2 运行时优化
- **增量计算:** 只计算可见区域的差异
- **虚拟滚动:** 大文件分块显示
- **缓存机制:** 缓存编码检测结果
- **异步操作:** 文件I/O在后台线程
- **内存池:** 减少内存分配开销

### 5.3 算法优化
- Myers算法 + Patience diff组合
- 字符级差异按需计算
- 相似度评估优化
- 早期终止策略

## 6. 数据模型

### 6.1 核心数据结构
```cpp
// 文档模型
class TextDocument {
    QString filePath;
    QString encoding;
    QString content;
    QList<QString> lines;
    qint64 fileSize;
    QDateTime lastModified;
};

// 差异结果
class DiffResult {
    QList<DiffChange> changes;
    int unchangedCount;
    int insertedCount;
    int deletedCount;
    int modifiedCount;
};

// 比较会话
class ComparisonSession {
    TextDocument leftDoc;
    TextDocument rightDoc;
    DiffResult diffResult;
    QString baseDoc; // 用于三方合并
};
```

### 6.2 配置管理
```cpp
struct Settings {
    // 界面设置
    bool darkTheme;
    QString fontFamily;
    int fontSize;
    
    // 比较设置
    bool ignoreWhitespace;
    bool caseSensitive;
    QString defaultEncoding;
    
    // 性能设置
    int maxFileSizeMB;
    bool enableCache;
    
    // 最近文件
    QStringList recentFiles;
};
```

## 7. 错误处理

### 7.1 文件相关错误
- 文件不存在
- 权限不足
- 编码检测失败
- 文件过大

### 7.2 内存相关错误
- 内存不足
- 大文件处理
- 缓存溢出

### 7.3 用户界面
- 友好的错误提示
- 错误恢复选项
- 详细日志记录

## 8. 开发里程碑

### Phase 1: 基础框架（2-3周）
- 项目结构搭建
- CMake构建配置
- Qt基础窗口
- 文件加载和显示

### Phase 2: 核心比较功能（3-4周）
- Myers算法实现
- 差异显示UI
- 编码检测和处理
- 基础差异导航

### Phase 3: UI完善（2-3周）
- 现代化UI设计
- 拖拽支持
- 暗色主题
- 工具栏和菜单

### Phase 4: 高级功能（3-4周）
- 文件夹比较
- 三方合并
- 语法高亮
- 查找替换

### Phase 5: 优化和测试（2-3周）
- 性能优化
- 单元测试
- 集成测试
- Bug修复

**总预计时间:** 12-17周

## 9. 风险评估

### 9.1 技术风险
- **Myers算法性能:** 需要仔细实现和测试
- **编码处理:** 边界情况较多，需要 robust 实现
- **大文件处理:** 需要充分的内存管理

### 9.2 进度风险
- Qt学习曲线可能影响初期进度
- UI美观度需要多次迭代
- 性能优化可能需要额外时间

### 9.3 缓解措施
- 分阶段开发，每个阶段都有可交付成果
- 早期性能测试，及时发现问题
- 使用成熟的第三方库（如ICU处理编码）

## 10. 后续扩展

### 10.1 功能扩展
- 版本控制系统集成（Git、SVN）
- 云存储支持（FTP、SFTP）
- 插件系统
- 脚本自动化

### 10.2 平台扩展
- 移植到macOS
- 移植到Linux
- Web版本（基于WebAssembly）

### 10.3 性能扩展
- 支持超大文件（GB级）
- 多线程差异计算
- GPU加速渲染

---

**下一步:** 编写详细的实施计划，包括具体的开发任务、技术细节和验收标准。