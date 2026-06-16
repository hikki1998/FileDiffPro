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
    
    const int lineNumberAreaWidth = 50;
    setViewportMargins(QMargins(lineNumberAreaWidth + 5, 0, 0, 0));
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
            int lineHeight = qRound(blockBoundingRect(block).height());
            painter.drawText(0, top, lineNumberAreaWidth - 5, lineHeight,
                           Qt::AlignRight, number);
        }
        
        block = block.next();
        top = bottom;
        bottom = top + qRound(blockBoundingRect(block).height());
        ++blockNumber;
    }
}