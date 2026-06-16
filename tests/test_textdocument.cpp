#include <QtTest/QtTest>
#include "core/TextDocument.h"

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
};

QTEST_MAIN(TestTextDocument)
#include "test_textdocument.moc"