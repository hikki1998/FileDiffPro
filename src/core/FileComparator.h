#ifndef FILECOMPARATOR_H
#define FILECOMPARATOR_H

#include "DiffEngine.h"
#include "TextDocument.h"
#include "CodecManager.h"
#include <QObject>
#include <QFuture>
#include <QFutureWatcher>

class FileComparator : public QObject {
    Q_OBJECT

public:
    explicit FileComparator(QObject* parent = nullptr);
    
    struct ComparisonResult {
        bool success;
        QString error;
        TextDocument leftDocument;
        TextDocument rightDocument;
        DiffEngine::DiffResult diffResult;
        
        ComparisonResult() : success(false) {}
    };
    
    ComparisonResult compareFiles(const QString& leftPath, const QString& rightPath);
    ComparisonResult compareTexts(const QString& leftText, const QString& rightText,
                                  const QString& encoding = "UTF-8");
    
    void compareFilesAsync(const QString& leftPath, const QString& rightPath);
    void compareTextsAsync(const QString& leftText, const QString& rightText,
                          const QString& encoding = "UTF-8");
    
signals:
    void comparisonFinished(const ComparisonResult& result);
    void comparisonProgress(int percentage);

private:
    DiffEngine m_diffEngine;
    CodecManager* m_codecManager;
    
    ComparisonResult performComparison(TextDocument& leftDoc, TextDocument& rightDoc);
};

#endif // FILECOMPARATOR_H