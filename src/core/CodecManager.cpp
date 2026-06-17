#include "CodecManager.h"
#include <QTextCodec>
#include <QDebug>

CodecManager* CodecManager::instance() {
    static CodecManager instance;
    return &instance;
}

CodecManager::CodecManager() {
    m_supportedEncodings << "UTF-8"
                        << "UTF-16"
                        << "UTF-16LE"
                        << "UTF-16BE"
                        << "GBK"
                        << "GB2312"
                        << "Big5"
                        << "ISO-8859-1"
                        << "Windows-1252"
                        << "System";
}

CodecManager::~CodecManager() {
}

CodecManager::EncodingDetectionResult CodecManager::detectEncoding(const QByteArray& data) {
    EncodingDetectionResult result;
    
    if (data.isEmpty()) {
        result.encoding = "UTF-8";
        result.confidence = 1.0;
        return result;
    }

    if (data.startsWith(QByteArray::fromHex("EFBBBF"))) {
        result.encoding = "UTF-8";
        result.confidence = 1.0;
        return result;
    }

    if (data.startsWith(QByteArray::fromHex("FFFE"))) {
        result.encoding = "UTF-16LE";
        result.confidence = 1.0;
        return result;
    }

    if (data.startsWith(QByteArray::fromHex("FEFF"))) {
        result.encoding = "UTF-16BE";
        result.confidence = 1.0;
        return result;
    }
    
    if (isLikelyUTF8(data)) {
        result.encoding = "UTF-8";
        result.confidence = 0.95;
        return result;
    }
    
    if (isLikelyUTF16LE(data)) {
        result.encoding = "UTF-16LE";
        result.confidence = 0.9;
        return result;
    }
    
    if (isLikelyUTF16BE(data)) {
        result.encoding = "UTF-16BE";
        result.confidence = 0.9;
        return result;
    }
    
    if (isLikelyGBK(data)) {
        result.encoding = "GBK";
        result.confidence = 0.8;
        return result;
    }
    
    result.encoding = "UTF-8";
    result.confidence = 0.3;
    return result;
}

QString CodecManager::decode(const QByteArray& data, const QString& encoding) {
    QTextCodec *codec = QTextCodec::codecForName(encoding.toUtf8());
    if (!codec) {
        codec = QTextCodec::codecForLocale();
    }
    
    QByteArray payload = data;
    if (encoding.compare("UTF-8", Qt::CaseInsensitive) == 0 && payload.startsWith(QByteArray::fromHex("EFBBBF"))) {
        payload.remove(0, 3);
    } else if ((encoding.compare("UTF-16LE", Qt::CaseInsensitive) == 0 || encoding.compare("UTF-16", Qt::CaseInsensitive) == 0)
               && payload.startsWith(QByteArray::fromHex("FFFE"))) {
        payload.remove(0, 2);
    } else if (encoding.compare("UTF-16BE", Qt::CaseInsensitive) == 0 && payload.startsWith(QByteArray::fromHex("FEFF"))) {
        payload.remove(0, 2);
    }

    QTextCodec::ConverterState state;
    QString text = codec->toUnicode(payload.constData(), payload.size(), &state);
    
    if (state.invalidChars > 0) {
        qWarning() << "Invalid characters found during decoding with" << encoding;
    }
    
    return text;
}

QByteArray CodecManager::encode(const QString& text, const QString& encoding) {
    QTextCodec *codec = QTextCodec::codecForName(encoding.toUtf8());
    if (!codec) {
        codec = QTextCodec::codecForLocale();
    }
    
    return codec->fromUnicode(text);
}

QStringList CodecManager::supportedEncodings() const {
    return m_supportedEncodings;
}

bool CodecManager::isValidEncoding(const QString& encoding) const {
    return m_supportedEncodings.contains(encoding);
}

bool CodecManager::isLikelyUTF8(const QByteArray& data) const {
    int nBytes = 0;
    
    for (uchar byte : data) {
        if (nBytes == 0) {
            if ((byte >> 7) == 0) {
                continue;
            } else if ((byte >> 5) == 0b110) {
                nBytes = 1;
            } else if ((byte >> 4) == 0b1110) {
                nBytes = 2;
            } else if ((byte >> 3) == 0b11110) {
                nBytes = 3;
            } else {
                return false;
            }
        } else {
            if ((byte >> 6) != 0b10) {
                return false;
            }
            nBytes--;
        }
    }
    
    return nBytes == 0;
}

bool CodecManager::isLikelyUTF16LE(const QByteArray& data) const {
    if (data.size() < 2) return false;
    if (data[0] == 0xFF && data[1] == 0xFE) return true;
    return false;
}

bool CodecManager::isLikelyUTF16BE(const QByteArray& data) const {
    if (data.size() < 2) return false;
    if (data[0] == 0xFE && data[1] == 0xFF) return true;
    return false;
}

bool CodecManager::isLikelyGBK(const QByteArray& data) const {
    QTextCodec *codec = QTextCodec::codecForName("GBK");
    if (!codec) return false;
    
    QTextCodec::ConverterState state;
    QString text = codec->toUnicode(data.constData(), data.size(), &state);
    
    return state.invalidChars < data.size() * 0.1;
}