#include "FileComparator.h"
#include <QtConcurrent>

FileComparator::FileComparator(QObject* parent)
    : QObject(parent)
    , m_nextRequestId(0)
{
}

FileComparator::ComparisonResult FileComparator::compareFiles(const QString& leftPath, const QString& rightPath) {
    ComparisonResult result;
    
    if (!result.leftDocument.loadFromFile(leftPath)) {
        result.error = QString("Failed to load left file: %1").arg(result.leftDocument.errorString());
        return result;
    }
    
    if (!result.rightDocument.loadFromFile(rightPath)) {
        result.error = QString("Failed to load right file: %1").arg(result.rightDocument.errorString());
        return result;
    }
    
    result = performComparison(result.leftDocument, result.rightDocument);
    return result;
}

FileComparator::ComparisonResult FileComparator::compareTexts(const QString& leftText, const QString& rightText,
                                                              const QString& encoding) {
    ComparisonResult result;
    
    if (!result.leftDocument.loadFromText(leftText, encoding)) {
        result.error = "Failed to load left text";
        return result;
    }
    
    if (!result.rightDocument.loadFromText(rightText, encoding)) {
        result.error = "Failed to load right text";
        return result;
    }
    
    result = performComparison(result.leftDocument, result.rightDocument);
    return result;
}

void FileComparator::compareFilesAsync(const QString& leftPath, const QString& rightPath) {
    const quint64 requestId = ++m_nextRequestId;
    QFuture<ComparisonResult> future = QtConcurrent::run([this, leftPath, rightPath, requestId]() {
        ComparisonResult result = compareFiles(leftPath, rightPath);
        result.requestId = requestId;
        return result;
    });
    
    QFutureWatcher<ComparisonResult>* watcher = new QFutureWatcher<ComparisonResult>(this);
    connect(watcher, &QFutureWatcher<ComparisonResult>::finished, [this, watcher]() {
        ComparisonResult result = watcher->result();
        emit comparisonFinished(result);
        watcher->deleteLater();
    });
    
    watcher->setFuture(future);
}

void FileComparator::compareTextsAsync(const QString& leftText, const QString& rightText,
                                      const QString& encoding) {
    const quint64 requestId = ++m_nextRequestId;
    QFuture<ComparisonResult> future = QtConcurrent::run([this, leftText, rightText, encoding, requestId]() {
        ComparisonResult result = compareTexts(leftText, rightText, encoding);
        result.requestId = requestId;
        return result;
    });
    
    QFutureWatcher<ComparisonResult>* watcher = new QFutureWatcher<ComparisonResult>(this);
    connect(watcher, &QFutureWatcher<ComparisonResult>::finished, [this, watcher]() {
        ComparisonResult result = watcher->result();
        emit comparisonFinished(result);
        watcher->deleteLater();
    });
    
    watcher->setFuture(future);
}

FileComparator::ComparisonResult FileComparator::performComparison(TextDocument& leftDoc, TextDocument& rightDoc) {
    ComparisonResult result;
    
    result.leftDocument = leftDoc;
    result.rightDocument = rightDoc;
    
    result.diffResult = m_diffEngine.computeDiff(leftDoc.lines(), rightDoc.lines());
    
    result.success = true;
    return result;
}