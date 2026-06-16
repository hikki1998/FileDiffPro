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