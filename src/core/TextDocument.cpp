#include "TextDocument.h"
#include <QFile>
#include <QTextStream>
#include <QTextCodec>

TextDocument::TextDocument()
    : m_filePath()
    , m_fileName()
    , m_encoding("UTF-8")
    , m_content()
    , m_lines()
    , m_fileSize(0)
    , m_lastModified()
    , m_isValid(false)
    , m_errorString()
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
        m_isValid = false;
        m_content.clear();
        m_lines.clear();
        m_filePath.clear();
        m_fileName.clear();
        m_fileSize = 0;
        m_lastModified = QDateTime();
        return false;
    }
    
    if (!file.open(QIODevice::ReadOnly | QIODevice::Text)) {
        m_errorString = QString("Cannot open file: %1").arg(file.errorString());
        m_isValid = false;
        m_content.clear();
        m_lines.clear();
        m_filePath.clear();
        m_fileName.clear();
        m_fileSize = 0;
        m_lastModified = QDateTime();
        return false;
    }
    
    QFileInfo fileInfo(file);
    m_filePath = fileInfo.absoluteFilePath();
    m_fileName = fileInfo.fileName();
    m_fileSize = fileInfo.size();
    m_lastModified = fileInfo.lastModified();
    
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