#include "MainWindow.h"
#include "DiffTextEdit.h"
#include "DiffScrollBar.h"
#include "EncodingComboBox.h"
#include <QMenuBar>
#include <QToolBar>
#include <QStatusBar>
#include <QFileDialog>
#include <QMessageBox>
#include <QUrl>
#include <QMimeData>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QShortcut>
#include <QTextCursor>
#include <QTextBlock>
#include <QFile>
#include <QIcon>
#include <QMouseEvent>

MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent)
    , m_splitter(nullptr)
    , m_leftEdit(nullptr)
    , m_rightEdit(nullptr)
    , m_diffScrollBar(nullptr)
    , m_leftEncodingCombo(nullptr)
    , m_rightEncodingCombo(nullptr)
    , m_titleBar(nullptr)
    , m_statusLabel(nullptr)
    , m_prevButton(nullptr)
    , m_nextButton(nullptr)
    , m_comparator(new FileComparator(this))
    , m_currentDiffIndex(-1)
    , m_currentRequestId(0)
    , m_draggingWindow(false)
{
    setupUI();
    setupMenuBar();
    setupToolBar();
    setupStatusBar();
    connectSignals();
    
    setWindowTitle("FileDiff Pro");
    setWindowIcon(QIcon(":/icons/diff.svg"));
    setWindowFlags(Qt::FramelessWindowHint | Qt::Window);
    resize(1200, 800);
    
    // Enable drag and drop
    setAcceptDrops(true);
}

MainWindow::~MainWindow() {
}

void MainWindow::setupUI() {
    QWidget* centralWidget = new QWidget(this);
    centralWidget->setObjectName("appRoot");
    setCentralWidget(centralWidget);
    
    QVBoxLayout* mainLayout = new QVBoxLayout(centralWidget);
    mainLayout->setContentsMargins(0, 0, 0, 0);
    mainLayout->setSpacing(0);

    m_titleBar = new QWidget(this);
    m_titleBar->setObjectName("titleBar");
    QHBoxLayout* titleBarLayout = new QHBoxLayout(m_titleBar);
    titleBarLayout->setContentsMargins(14, 6, 8, 6);
    titleBarLayout->setSpacing(8);

    QLabel* windowIcon = new QLabel(this);
    windowIcon->setObjectName("windowIcon");
    windowIcon->setPixmap(QIcon(":/icons/diff.svg").pixmap(20, 20));
    QLabel* windowTitle = new QLabel("FileDiff Pro", this);
    windowTitle->setObjectName("windowTitle");
    QPushButton* minimizeButton = new QPushButton("-", this);
    minimizeButton->setObjectName("windowButton");
    QPushButton* maximizeButton = new QPushButton("[]", this);
    maximizeButton->setObjectName("windowButton");
    QPushButton* closeButton = new QPushButton("X", this);
    closeButton->setObjectName("closeButton");

    titleBarLayout->addWidget(windowIcon);
    titleBarLayout->addWidget(windowTitle);
    titleBarLayout->addStretch();
    titleBarLayout->addWidget(minimizeButton);
    titleBarLayout->addWidget(maximizeButton);
    titleBarLayout->addWidget(closeButton);

    connect(minimizeButton, &QPushButton::clicked, this, &MainWindow::showMinimized);
    connect(maximizeButton, &QPushButton::clicked, this, [this]() {
        isMaximized() ? showNormal() : showMaximized();
    });
    connect(closeButton, &QPushButton::clicked, this, &MainWindow::close);

    QWidget* bodyWidget = new QWidget(this);
    bodyWidget->setObjectName("bodyWidget");
    QVBoxLayout* bodyLayout = new QVBoxLayout(bodyWidget);
    bodyLayout->setContentsMargins(18, 14, 18, 14);
    bodyLayout->setSpacing(12);

    QWidget* heroBar = new QWidget(this);
    heroBar->setObjectName("heroBar");
    QHBoxLayout* heroLayout = new QHBoxLayout(heroBar);
    heroLayout->setContentsMargins(18, 14, 18, 14);
    heroLayout->setSpacing(14);

    QLabel* brandIcon = new QLabel(this);
    brandIcon->setObjectName("brandIcon");
    brandIcon->setAlignment(Qt::AlignCenter);
    brandIcon->setPixmap(QIcon(":/icons/diff.svg").pixmap(34, 34));

    QLabel* titleLabel = new QLabel("FileDiff Pro", this);
    titleLabel->setObjectName("titleLabel");
    QLabel* subtitleLabel = new QLabel("Drop two files here or open them from the toolbar", this);
    subtitleLabel->setObjectName("subtitleLabel");

    QVBoxLayout* titleLayout = new QVBoxLayout();
    titleLayout->setContentsMargins(0, 0, 0, 0);
    titleLayout->setSpacing(2);
    titleLayout->addWidget(titleLabel);
    titleLayout->addWidget(subtitleLabel);

    heroLayout->addWidget(brandIcon);
    heroLayout->addLayout(titleLayout);
    heroLayout->addStretch();

    QWidget* commandBar = new QWidget(this);
    commandBar->setObjectName("commandBar");
    QHBoxLayout* commandLayout = new QHBoxLayout(commandBar);
    commandLayout->setContentsMargins(12, 8, 12, 8);
    commandLayout->setSpacing(10);

    QLabel* leftLabel = new QLabel("Left", this);
    m_leftEncodingCombo = new EncodingComboBox(this);
    QLabel* rightLabel = new QLabel("Right", this);
    m_rightEncodingCombo = new EncodingComboBox(this);
    m_prevButton = new QPushButton("Previous", this);
    m_prevButton->setIcon(QIcon(":/icons/compare.svg"));
    m_nextButton = new QPushButton("Next", this);
    m_nextButton->setIcon(QIcon(":/icons/compare.svg"));

    commandLayout->addWidget(leftLabel);
    commandLayout->addWidget(m_leftEncodingCombo);
    commandLayout->addSpacing(8);
    commandLayout->addWidget(rightLabel);
    commandLayout->addWidget(m_rightEncodingCombo);
    commandLayout->addStretch();
    commandLayout->addWidget(m_prevButton);
    commandLayout->addWidget(m_nextButton);

    m_splitter = new QSplitter(Qt::Horizontal, this);
    m_splitter->setObjectName("editorSplitter");
    m_splitter->setHandleWidth(8);

    QWidget* leftCard = new QWidget(this);
    leftCard->setObjectName("editorCard");
    QVBoxLayout* leftCardLayout = new QVBoxLayout(leftCard);
    leftCardLayout->setContentsMargins(10, 10, 10, 10);
    leftCardLayout->setSpacing(8);
    QLabel* leftTitle = new QLabel("Original", this);
    leftTitle->setObjectName("panelTitle");
    m_leftEdit = new DiffTextEdit(this);
    m_leftEdit->setPlaceholderText("Drop or open the first file\n\nSupported: source code, config, logs, text files");
    leftCardLayout->addWidget(leftTitle);
    leftCardLayout->addWidget(m_leftEdit);

    QWidget* rightCard = new QWidget(this);
    rightCard->setObjectName("editorCard");
    QVBoxLayout* rightCardLayout = new QVBoxLayout(rightCard);
    rightCardLayout->setContentsMargins(10, 10, 10, 10);
    rightCardLayout->setSpacing(8);
    QLabel* rightTitle = new QLabel("Modified", this);
    rightTitle->setObjectName("panelTitle");
    m_rightEdit = new DiffTextEdit(this);
    m_rightEdit->setPlaceholderText("Drop or open the second file\n\nDifferences will be highlighted automatically");
    rightCardLayout->addWidget(rightTitle);
    rightCardLayout->addWidget(m_rightEdit);

    m_splitter->addWidget(leftCard);
    m_splitter->addWidget(rightCard);
    m_splitter->setSizes({600, 600});

    m_diffScrollBar = new DiffScrollBar(Qt::Vertical, this);
    m_diffScrollBar->setObjectName("overviewBar");

    QHBoxLayout* contentLayout = new QHBoxLayout();
    contentLayout->setContentsMargins(0, 0, 0, 0);
    contentLayout->setSpacing(10);
    contentLayout->addWidget(m_splitter);
    contentLayout->addWidget(m_diffScrollBar);

    bodyLayout->addWidget(heroBar);
    bodyLayout->addWidget(commandBar);
    bodyLayout->addLayout(contentLayout, 1);

    mainLayout->addWidget(m_titleBar);
    mainLayout->addWidget(bodyWidget, 1);
}

void MainWindow::setupMenuBar() {
    // File menu
    QMenu* fileMenu = menuBar()->addMenu("&File");
    
    m_openAction = new QAction(QIcon(":/icons/open.svg"), "&Open Files...", this);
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
    
    connect(m_leftEncodingCombo, &EncodingComboBox::encodingChanged,
            this, &MainWindow::onLeftEncodingChanged);
    connect(m_rightEncodingCombo, &EncodingComboBox::encodingChanged,
            this, &MainWindow::onRightEncodingChanged);
    
    QShortcut* prevShortcut = new QShortcut(QKeySequence("Ctrl+P"), this);
    connect(prevShortcut, &QShortcut::activated, this, &MainWindow::onPreviousDiff);

    QShortcut* nextShortcut = new QShortcut(QKeySequence("Ctrl+N"), this);
    connect(nextShortcut, &QShortcut::activated, this, &MainWindow::onNextDiff);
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

void MainWindow::onComparisonFinished(const FileComparator::ComparisonResult& result) {
    if (result.requestId != 0 && result.requestId < m_currentRequestId) {
        return;
    }
    if (result.requestId != 0) {
        m_currentRequestId = result.requestId;
    }

    m_currentResult = result;
    m_currentDiffIndex = -1;
    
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
    m_diffScrollBar->setLineCount(qMax(result.leftDocument.lines().size(), result.rightDocument.lines().size()));
    
    // Update status
    updateStatusBar();
    
    // Update navigation
    updateDiffDisplay();
    
    if (!result.diffResult.changes.isEmpty()) {
        // Auto-navigate to first diff
        onNextDiff();
    } else {
        m_statusLabel->setText("No differences found");
    }
}

void MainWindow::onEncodingChanged(const QString& encoding) {
    Q_UNUSED(encoding);
}

void MainWindow::onLeftEncodingChanged(const QString& encoding) {
    if (m_currentResult.leftDocument.fileName().isEmpty()) {
        return;
    }
    
    TextDocument newDoc;
    QString filePath = m_currentResult.leftDocument.filePath();
    
    if (encoding != "Auto-Detect") {
        QFile file(filePath);
        if (file.open(QIODevice::ReadOnly)) {
            QByteArray data = file.readAll();
            CodecManager* codecManager = CodecManager::instance();
            QString text = codecManager->decode(data, encoding);
            newDoc.loadFromText(text, encoding);
            newDoc.setFilePath(filePath);
            file.close();
        }
    } else {
        newDoc.loadFromFile(filePath);
    }
    
    if (newDoc.isValid()) {
        m_currentResult.leftDocument = newDoc;
        m_leftEdit->setDocument(newDoc);
        
        m_comparator->compareTextsAsync(m_currentResult.leftDocument.content(),
                                       m_currentResult.rightDocument.content(),
                                       m_currentResult.rightDocument.encoding());
    }
}

void MainWindow::onRightEncodingChanged(const QString& encoding) {
    if (m_currentResult.rightDocument.fileName().isEmpty()) {
        return;
    }
    
    TextDocument newDoc;
    QString filePath = m_currentResult.rightDocument.filePath();
    
    if (encoding != "Auto-Detect") {
        QFile file(filePath);
        if (file.open(QIODevice::ReadOnly)) {
            QByteArray data = file.readAll();
            CodecManager* codecManager = CodecManager::instance();
            QString text = codecManager->decode(data, encoding);
            newDoc.loadFromText(text, encoding);
            newDoc.setFilePath(filePath);
            file.close();
        }
    } else {
        newDoc.loadFromFile(filePath);
    }
    
    if (newDoc.isValid()) {
        m_currentResult.rightDocument = newDoc;
        m_rightEdit->setDocument(newDoc);
        
        m_comparator->compareTextsAsync(m_currentResult.leftDocument.content(),
                                       m_currentResult.rightDocument.content(),
                                       m_currentResult.rightDocument.encoding());
    }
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

void MainWindow::mousePressEvent(QMouseEvent* event) {
    if (event->button() == Qt::LeftButton && m_titleBar && m_titleBar->geometry().contains(event->pos())) {
        m_draggingWindow = true;
        m_dragStartPosition = event->globalPos() - frameGeometry().topLeft();
        event->accept();
        return;
    }
    QMainWindow::mousePressEvent(event);
}

void MainWindow::mouseMoveEvent(QMouseEvent* event) {
    if (m_draggingWindow && (event->buttons() & Qt::LeftButton) && !isMaximized()) {
        move(event->globalPos() - m_dragStartPosition);
        event->accept();
        return;
    }
    QMainWindow::mouseMoveEvent(event);
}

void MainWindow::mouseReleaseEvent(QMouseEvent* event) {
    m_draggingWindow = false;
    QMainWindow::mouseReleaseEvent(event);
}

void MainWindow::updateDiffDisplay() {
    // Update button states
    m_prevButton->setEnabled(!m_currentResult.diffResult.changes.isEmpty());
    m_nextButton->setEnabled(!m_currentResult.diffResult.changes.isEmpty());
}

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

void MainWindow::updateStatusBar() {
    const auto& stats = m_currentResult.diffResult;
    QString status = QString("Unchanged: %1 | Inserted: %2 | Deleted: %3 | Modified: %4")
                     .arg(stats.unchangedCount)
                     .arg(stats.insertedCount)
                     .arg(stats.deletedCount)
                     .arg(stats.modifiedCount);
    
    m_statusLabel->setText(status);
}