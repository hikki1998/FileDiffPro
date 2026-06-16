#ifndef DIFFTEXTEDIT_H
#define DIFFTEXTEDIT_H

#include <QPlainTextEdit>
#include <QTextCharFormat>
#include "../core/TextDocument.h"
#include "../core/DiffEngine.h"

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