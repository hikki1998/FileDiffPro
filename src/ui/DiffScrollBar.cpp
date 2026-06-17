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
        
        int startLine = change.oldStart;
        int endLine = change.oldEnd;
        if (change.type == DiffEngine::Inserted) {
            startLine = change.newStart;
            endLine = change.newEnd;
        }
        if (endLine <= startLine) {
            endLine = startLine + 1;
        }
        
        // Calculate rectangle for this change
        int y = grooveRect.top() + qRound(startLine * scale);
        int height = qMax(2, qRound((endLine - startLine) * scale));
        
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