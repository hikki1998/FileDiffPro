#include <QtTest/QtTest>
#include "../src/core/CodecManager.h"

class TestCodecManager : public QObject {
    Q_OBJECT

private slots:
    void testSingleton() {
        auto* instance1 = CodecManager::instance();
        auto* instance2 = CodecManager::instance();
        QCOMPARE(instance1, instance2);
    }
    
    void testDetectUTF8() {
        CodecManager* manager = CodecManager::instance();
        QByteArray data = "Hello 世界";
        auto result = manager->detectEncoding(data);
        QCOMPARE(result.encoding, QString("UTF-8"));
        QVERIFY(result.confidence > 0.9);
    }
    
    void testDecodeEncode() {
        CodecManager* manager = CodecManager::instance();
        QString original = "测试文本";
        QByteArray encoded = manager->encode(original, "UTF-8");
        QString decoded = manager->decode(encoded, "UTF-8");
        QCOMPARE(decoded, original);
    }
    
    void testSupportedEncodings() {
        CodecManager* manager = CodecManager::instance();
        QStringList encodings = manager->supportedEncodings();
        QVERIFY(encodings.contains("UTF-8"));
        QVERIFY(encodings.contains("GBK"));
    }
    
    void testEmptyData() {
        CodecManager* manager = CodecManager::instance();
        QByteArray emptyData;
        auto result = manager->detectEncoding(emptyData);
        QCOMPARE(result.encoding, QString("UTF-8"));
        QCOMPARE(result.confidence, 1.0);
    }
    
    void testValidEncoding() {
        CodecManager* manager = CodecManager::instance();
        QVERIFY(manager->isValidEncoding("UTF-8"));
        QVERIFY(manager->isValidEncoding("GBK"));
        QVERIFY(!manager->isValidEncoding("InvalidEncoding"));
    }
    
    void testDefaultEncoding() {
        CodecManager* manager = CodecManager::instance();
        QCOMPARE(manager->defaultEncoding(), QString("UTF-8"));
    }

    void testUtf8BomDetection() {
        QByteArray data = QByteArray::fromHex("EFBBBF") + QByteArray("hello");
        auto result = CodecManager::instance()->detectEncoding(data);
        QCOMPARE(result.encoding, QString("UTF-8"));
        QVERIFY(result.confidence >= 0.9);
    }

    void testUtf16LeBomDetection() {
        QByteArray data = QByteArray::fromHex("FFFE68006500");
        auto result = CodecManager::instance()->detectEncoding(data);
        QVERIFY(result.encoding.contains("UTF-16"));
        QVERIFY(result.confidence >= 0.9);
    }

    void testGbkDecode() {
        QString text = CodecManager::instance()->decode(QByteArray::fromHex("D6D0CEC4"), "GBK");
        QCOMPARE(text, QString::fromUtf8("中文"));
    }
};

QTEST_MAIN(TestCodecManager)
#include "test_codecmanager.moc"