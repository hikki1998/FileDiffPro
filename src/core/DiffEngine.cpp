#include "DiffEngine.h"
#include <QDebug>
#include <algorithm>

DiffEngine::DiffEngine() {
}

DiffEngine::DiffResult DiffEngine::computeDiff(const QStringList& oldLines, const QStringList& newLines) {
    DiffResult result;
    
    if (oldLines.isEmpty() && newLines.isEmpty()) {
        return result;
    }
    
    if (oldLines.isEmpty()) {
        result.changes.append(Change(Inserted, 0, 0, 0, newLines.size()));
        result.insertedCount = newLines.size();
        return result;
    }
    
    if (newLines.isEmpty()) {
        result.changes.append(Change(Deleted, 0, oldLines.size(), 0, 0));
        result.deletedCount = oldLines.size();
        return result;
    }
    
    QList<QPair<int, int>> lcs = computeLCS(oldLines, newLines);
    convertLCSToChanges(lcs, oldLines, newLines, result);
    
    return result;
}

DiffEngine::DiffResult DiffEngine::computeDiff(const QString& oldText, const QString& newText) {
    QStringList oldLines = oldText.split('\n');
    QStringList newLines = newText.split('\n');
    return computeDiff(oldLines, newLines);
}

QList<DiffEngine::Change> DiffEngine::computeCharLevelDiff(const QString& oldLine, const QString& newLine) {
    QList<Change> changes;
    
    if (oldLine == newLine) {
        return changes;
    }
    
    int oldLen = oldLine.length();
    int newLen = newLine.length();
    int minLen = qMin(oldLen, newLen);
    
    int start = 0;
    while (start < minLen && oldLine[start] == newLine[start]) {
        start++;
    }
    
    int oldEnd = oldLen - 1;
    int newEnd = newLen - 1;
    
    while (oldEnd >= start && newEnd >= start && oldLine[oldEnd] == newLine[newEnd]) {
        oldEnd--;
        newEnd--;
    }
    
    if (start <= oldEnd || start <= newEnd) {
        ChangeType type;
        if (start > oldEnd) {
            type = Inserted;
        } else if (start > newEnd) {
            type = Deleted;
        } else {
            type = Modified;
        }
        
        changes.append(Change(type, start, oldEnd + 1, start, newEnd + 1));
    }
    
    return changes;
}

QList<QPair<int, int>> DiffEngine::computeLCS(const QStringList& oldLines, const QStringList& newLines) {
    int m = oldLines.size();
    int n = newLines.size();
    
    QVector<QVector<int>> dp(m + 1, QVector<int>(n + 1, 0));
    
    for (int i = 1; i <= m; i++) {
        for (int j = 1; j <= n; j++) {
            if (oldLines[i-1] == newLines[j-1]) {
                dp[i][j] = dp[i-1][j-1] + 1;
            } else {
                dp[i][j] = qMax(dp[i-1][j], dp[i][j-1]);
            }
        }
    }
    
    QList<QPair<int, int>> lcs;
    int i = m, j = n;
    
    while (i > 0 && j > 0) {
        if (oldLines[i-1] == newLines[j-1]) {
            lcs.prepend(qMakePair(i-1, j-1));
            i--;
            j--;
        } else if (dp[i-1][j] > dp[i][j-1]) {
            i--;
        } else {
            j--;
        }
    }
    
    return lcs;
}

void DiffEngine::convertLCSToChanges(const QList<QPair<int, int>>& lcs,
                                     const QStringList& oldLines,
                                     const QStringList& newLines,
                                     DiffResult& result) {
    if (lcs.isEmpty()) {
        if (!oldLines.isEmpty()) {
            result.changes.append(Change(Deleted, 0, oldLines.size(), 0, 0));
            result.deletedCount = oldLines.size();
        }
        if (!newLines.isEmpty()) {
            result.changes.append(Change(Inserted, 0, 0, 0, newLines.size()));
            result.insertedCount = newLines.size();
        }
        return;
    }
    
    if (lcs.first().first > 0 || lcs.first().second > 0) {
        int oldEnd = lcs.first().first;
        int newEnd = lcs.first().second;
        
        if (oldEnd > 0 && newEnd > 0) {
            result.changes.append(Change(Modified, 0, oldEnd, 0, newEnd));
            result.modifiedCount++;
        } else if (oldEnd > 0) {
            result.changes.append(Change(Deleted, 0, oldEnd, 0, 0));
            result.deletedCount += oldEnd;
        } else if (newEnd > 0) {
            result.changes.append(Change(Inserted, 0, 0, 0, newEnd));
            result.insertedCount += newEnd;
        }
    }
    
    for (int i = 1; i < lcs.size(); i++) {
        const auto& prev = lcs[i-1];
        const auto& curr = lcs[i];
        
        int oldStart = prev.first + 1;
        int oldEnd = curr.first;
        int newStart = prev.second + 1;
        int newEnd = curr.second;
        
        int oldCount = oldEnd - oldStart;
        int newCount = newEnd - newStart;
        
        if (oldCount > 0 || newCount > 0) {
            if (oldCount > 0 && newCount > 0) {
                result.changes.append(Change(Modified, oldStart, oldEnd, newStart, newEnd));
                result.modifiedCount++;
            } else if (oldCount > 0) {
                result.changes.append(Change(Deleted, oldStart, oldEnd, newStart, newStart));
                result.deletedCount += oldCount;
            } else if (newCount > 0) {
                result.changes.append(Change(Inserted, oldStart, oldStart, newStart, newEnd));
                result.insertedCount += newCount;
            }
        }
    }
    
    int lastOldIdx = lcs.last().first;
    int lastNewIdx = lcs.last().second;
    
    if (lastOldIdx < oldLines.size() - 1 || lastNewIdx < newLines.size() - 1) {
        int oldStart = lastOldIdx + 1;
        int oldEnd = oldLines.size();
        int newStart = lastNewIdx + 1;
        int newEnd = newLines.size();
        
        int oldCount = oldEnd - oldStart;
        int newCount = newEnd - newStart;
        
        if (oldCount > 0 && newCount > 0) {
            result.changes.append(Change(Modified, oldStart, oldEnd, newStart, newEnd));
            result.modifiedCount++;
        } else if (oldCount > 0) {
            result.changes.append(Change(Deleted, oldStart, oldEnd, newStart, newStart));
            result.deletedCount += oldCount;
        } else if (newCount > 0) {
            result.changes.append(Change(Inserted, oldStart, oldStart, newStart, newEnd));
            result.insertedCount += newCount;
        }
    }
    
    result.unchangedCount = lcs.size();
}

QList<DiffEngine::Change> DiffEngine::myersDiff(const QStringList& oldLines, const QStringList& newLines) {
    QList<Change> changes;
    return changes;
}