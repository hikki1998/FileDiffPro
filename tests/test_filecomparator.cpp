#include <QtTest/QtTest>
#include "core/FileComparator.h"
#include <QFile>
#include <QTextStream>

class TestFileComparator : public QObject {
    Q_OBJECT

private slots:
    void initTestCase() {
        createTestFile("test_left.txt", "line1\nline2\nline3\n");
        createTestFile("test_right.txt", "line1\nline2_modified\nline3\n");
        createTestFile("test_identical.txt", "same\ncontent\nhere\n");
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
    
    void testAsyncComparison() {
        FileComparator comparator;
        QSignalSpy spy(&comparator, &FileComparator::comparisonFinished);
        
        comparator.compareFilesAsync("test_left.txt", "test_right.txt");
        
        QVERIFY(spy.wait(5000));
        QCOMPARE(spy.count(), 1);
        
        QList<QVariant> arguments = spy.takeFirst();
        FileComparator::ComparisonResult result = arguments[0].value<FileComparator::ComparisonResult>();
        QVERIFY(result.success);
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