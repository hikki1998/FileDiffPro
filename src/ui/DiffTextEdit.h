#ifndef DIFFTEXTEDIT_H
#define DIFFTEXTEDIT_H

#include <QPlainTextEdit>
#include "../core/TextDocument.h"
#include "../core/DiffEngine.h"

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