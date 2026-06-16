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