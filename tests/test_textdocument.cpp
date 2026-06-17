#include <QtTest/QtTest>
#include "../src/core/TextDocument.h"
#include <QTemporaryFile>

class TestTextDocument : public QObject {
    Q_OBJECT

private slots:
    void testLoadFromText() {
        TextDocument doc;
        QVERIFY(doc.loadFromText("Line 1\nLine 2\nLine 3", "UTF-8"));
        QVERIFY(doc.isValid());
        QCOMPARE(doc.lines().size(), 3);
        QCOMPARE(doc.lines()[0], QString("Line 1"));
        QCOMPARE(doc.encoding(), QString("UTF-8"));
    }
    
    void testInvalidFile() {
        TextDocument doc("nonexistent.txt");
        QVERIFY(!doc.isValid());
        QVERIFY(!doc.errorString().isEmpty());
    }

    void testLoadUtf8BomFile() {
        QTemporaryFile file;
        QVERIFY(file.open());
        file.write(QByteArray::fromHex("EFBBBF") + QByteArray("hello\nworld"));
        file.close();

        TextDocument doc;
        QVERIFY(doc.loadFromFile(file.fileName()));
        QCOMPARE(doc.content(), QString("hello\nworld"));
        QCOMPARE(doc.encoding(), QString("UTF-8"));
    }

    void testLoadUtf16LeFile() {
        QTemporaryFile file;
        QVERIFY(file.open());
        QByteArray data = QByteArray::fromHex("FFFE680065006C006C006F00");
        file.write(data);
        file.close();

        TextDocument doc;
        QVERIFY(doc.loadFromFile(file.fileName()));
        QCOMPARE(doc.content(), QString("hello"));
        QVERIFY(doc.encoding().contains("UTF-16"));
    }

    void testLoadGbkFile() {
        QTemporaryFile file;
        QVERIFY(file.open());
        file.write(QByteArray::fromHex("D6D0CEC4"));
        file.close();

        TextDocument doc;
        QVERIFY(doc.loadFromFile(file.fileName()));
        QCOMPARE(doc.content(), QString::fromUtf8("中文"));
        QCOMPARE(doc.encoding(), QString("GBK"));
    }
};

QTEST_MAIN(TestTextDocument)
#include "test_textdocument.moc"