#ifndef DIFFENGINE_H
#define DIFFENGINE_H

#include <QString>
#include <QStringList>
#include <QList>

class DiffEngine {
public:
    enum ChangeType {
        Unchanged,
        Inserted,
        Deleted,
        Modified
    };
    
    struct Change {
        ChangeType type;
        int oldStart;
        int oldEnd;
        int newStart;
        int newEnd;
        
        Change() : type(Unchanged), oldStart(0), oldEnd(0), newStart(0), newEnd(0) {}
        Change(ChangeType t, int os, int oe, int ns, int ne)
            : type(t), oldStart(os), oldEnd(oe), newStart(ns), newEnd(ne) {}
    };
    
    struct DiffResult {
        QList<Change> changes;
        int unchangedCount = 0;
        int insertedCount = 0;
        int deletedCount = 0;
        int modifiedCount = 0;
    };
    
    DiffEngine();
    
    DiffResult computeDiff(const QStringList& oldLines, const QStringList& newLines);
    DiffResult computeDiff(const QString& oldText, const QString& newText);
    
    QList<Change> computeCharLevelDiff(const QString& oldLine, const QString& newLine);

private:
    QList<Change> myersDiff(const QStringList& oldLines, const QStringList& newLines);
    
    QList<QPair<int, int>> computeLCS(const QStringList& oldLines, const QStringList& newLines);
    
    void convertLCSToChanges(const QList<QPair<int, int>>& lcs,
                             const QStringList& oldLines,
                             const QStringList& newLines,
                             DiffResult& result);
};

#endif // DIFFENGINE_H