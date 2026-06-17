#include <QtTest/QtTest>
#include "../src/core/FileComparator.h"
#include <QFile>
#include <QTextStream>

Q_DECLARE_METATYPE(FileComparator::ComparisonResult)

class TestFileComparator : public QObject {
    Q_OBJECT

private slots:
    void initTestCase() {
        qRegisterMetaType<FileComparator::ComparisonResult>("FileComparator::ComparisonResult");
        qRegisterMetaType<FileComparator::ComparisonResult>("ComparisonResult");
        createTestFile("test_left.txt", "line1\nline2\nline3");
        createTestFile("test_right.txt", "line1\nline2_modified\nline3");
        createTestFile("test_identical.txt", "same\ncontent\nhere");
    }
    
    void cleanupTestCase() {
        QFile::remove("test_left.txt");
        QFile::remove("test_right.txt");
        QFile::remove("test_identical.txt");
    }
    
    void testCompareFiles() {
        FileComparator comparator;
        auto result = comparator.compareFiles("test_left.txt", "test_right.txt");
        
        QVERIFY(result.success);
        QVERIFY(result.error.isEmpty());
        QVERIFY(!result.diffResult.changes.isEmpty());
        QCOMPARE(result.diffResult.unchangedCount, 2);
    }
    
    void testCompareIdenticalFiles() {
        FileComparator comparator;
        auto result = comparator.compareFiles("test_identical.txt", "test_identical.txt");
        
        QVERIFY(result.success);
        QVERIFY(result.diffResult.changes.isEmpty());
        QCOMPARE(result.diffResult.unchangedCount, 3);
    }
    
    void testCompareTexts() {
        FileComparator comparator;
        auto result = comparator.compareTexts("a\nb\nc", "a\nx\nc");
        
        QVERIFY(result.success);
        QCOMPARE(result.diffResult.changes.size(), 1);
        QCOMPARE(result.diffResult.changes[0].type, DiffEngine::Modified);
    }

    void testAsyncRequestIds() {
        FileComparator comparator;
        QSignalSpy spy(&comparator, &FileComparator::comparisonFinished);

        comparator.compareTextsAsync("a\nb", "a\nx");
        comparator.compareTextsAsync("same", "same");

        QVERIFY(spy.wait(3000));
        if (spy.size() < 2) {
            QVERIFY(spy.wait(3000));
        }
        QCOMPARE(spy.size(), 2);

        QList<quint64> ids;
        for (const auto& arguments : spy) {
            auto result = qvariant_cast<FileComparator::ComparisonResult>(arguments.at(0));
            QVERIFY(result.requestId > 0);
            ids.append(result.requestId);
        }
        QVERIFY(ids.contains(1));
        QVERIFY(ids.contains(2));
    }

private:
    void createTestFile(const QString& filename, const QString& content) {
        QFile file(filename);
        if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
            qWarning() << "Failed to create test file:" << filename;
            return;
        }
        QTextStream out(&file);
        out << content;
        file.close();
    }
};

QTEST_MAIN(TestFileComparator)
#include "test_filecomparator.moc"