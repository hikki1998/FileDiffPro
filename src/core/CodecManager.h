#ifndef CODECMANAGER_H
#define CODECMANAGER_H

#include <QString>
#include <QByteArray>
#include <QStringList>

class CodecManager {
public:
    struct EncodingDetectionResult {
        QString encoding;
        double confidence;
        QString error;
    };
    
    static CodecManager* instance();
    
    EncodingDetectionResult detectEncoding(const QByteArray& data);
    QString decode(const QByteArray& data, const QString& encoding);
    QByteArray encode(const QString& text, const QString& encoding);
    QStringList supportedEncodings() const;
    
    bool isValidEncoding(const QString& encoding) const;
    QString defaultEncoding() const { return "UTF-8"; }

private:
    CodecManager();
    ~CodecManager();
    
    static CodecManager* s_instance;
    QStringList m_supportedEncodings;
    
    bool isLikelyUTF8(const QByteArray& data) const;
    bool isLikelyUTF16LE(const QByteArray& data) const;
    bool isLikelyUTF16BE(const QByteArray& data) const;
    bool isLikelyGBK(const QByteArray& data) const;
};

#endif