#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QSplitter>
#include <QLabel>
#include <QPushButton>
#include <QPoint>
#include "../core/FileComparator.h"

class DiffTextEdit;
class DiffScrollBar;
class EncodingComboBox;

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
    void onLeftEncodingChanged(const QString& encoding);
    void onRightEncodingChanged(const QString& encoding);

protected:
    void dragEnterEvent(QDragEnterEvent* event) override;
    void dropEvent(QDropEvent* event) override;
    void mousePressEvent(QMouseEvent* event) override;
    void mouseMoveEvent(QMouseEvent* event) override;
    void mouseReleaseEvent(QMouseEvent* event) override;

private:
    void setupUI();
    void setupMenuBar();
    void setupToolBar();
    void setupStatusBar();
    void connectSignals();
    void updateDiffDisplay();
    void updateStatusBar();
    void scrollToDiff(int diffIndex);
    DiffEngine::ChangeType getCurrentChangeType(int diffIndex);
    
    // UI Components
    QSplitter* m_splitter;
    DiffTextEdit* m_leftEdit;
    DiffTextEdit* m_rightEdit;
    DiffScrollBar* m_diffScrollBar;
    EncodingComboBox* m_leftEncodingCombo;
    EncodingComboBox* m_rightEncodingCombo;
    QWidget* m_titleBar;
    
    QLabel* m_statusLabel;
    QPushButton* m_prevButton;
    QPushButton* m_nextButton;
    
    // Data
    FileComparator* m_comparator;
    FileComparator::ComparisonResult m_currentResult;
    int m_currentDiffIndex;
    quint64 m_currentRequestId;
    bool m_draggingWindow;
    QPoint m_dragStartPosition;
    
    // Actions
    QAction* m_openAction;
    QAction* m_exitAction;
    QAction* m_aboutAction;
};

#endif // MAINWINDOW_H