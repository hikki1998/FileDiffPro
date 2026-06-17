#include <QtTest/QtTest>
#include "../src/core/DiffEngine.h"

class TestDiffEngine : public QObject {
    Q_OBJECT

private slots:
    void testEmptyInputs() {
        DiffEngine engine;
        auto result = engine.computeDiff(QStringList(), QStringList());
        QVERIFY(result.changes.isEmpty());
        QCOMPARE(result.unchangedCount, 0);
    }
    
    void testIdenticalTexts() {
        DiffEngine engine;
        QStringList lines = {"line1", "line2", "line3"};
        auto result = engine.computeDiff(lines, lines);
        QVERIFY(result.changes.isEmpty());
        QCOMPARE(result.unchangedCount, 3);
    }
    
    void testInsertion() {
        DiffEngine engine;
        QStringList oldLines = {"line1", "line2"};
        QStringList newLines = {"line1", "line2", "line3"};
        auto result = engine.computeDiff(oldLines, newLines);
        QCOMPARE(result.changes.size(), 1);
        QCOMPARE(result.changes[0].type, DiffEngine::Inserted);
        QCOMPARE(result.insertedCount, 1);
    }
    
    void testDeletion() {
        DiffEngine engine;
        QStringList oldLines = {"line1", "line2", "line3"};
        QStringList newLines = {"line1", "line2"};
        auto result = engine.computeDiff(oldLines, newLines);
        QCOMPARE(result.changes.size(), 1);
        QCOMPARE(result.changes[0].type, DiffEngine::Deleted);
        QCOMPARE(result.deletedCount, 1);
    }
    
    void testModification() {
        DiffEngine engine;
        QStringList oldLines = {"line1", "old_line", "line3"};
        QStringList newLines = {"line1", "new_line", "line3"};
        auto result = engine.computeDiff(oldLines, newLines);
        QCOMPARE(result.changes.size(), 1);
        QCOMPARE(result.changes[0].type, DiffEngine::Modified);
        QCOMPARE(result.modifiedCount, 1);
    }
    
    void testComplexDiff() {
        DiffEngine engine;
        QStringList oldLines = {"a", "b", "c", "d", "e"};
        QStringList newLines = {"a", "x", "c", "y", "e"};
        auto result = engine.computeDiff(oldLines, newLines);
        QVERIFY(result.changes.size() >= 2);
        QCOMPARE(result.unchangedCount, 3);
    }
    
    void testCharLevelDiff() {
        DiffEngine engine;
        QString oldLine = "hello world";
        QString newLine = "hello there";
        auto changes = engine.computeCharLevelDiff(oldLine, newLine);
        QCOMPARE(changes.size(), 1);
        QCOMPARE(changes[0].type, DiffEngine::Modified);
    }
};

QTEST_MAIN(TestDiffEngine)
#include "test_diffengine.moc"