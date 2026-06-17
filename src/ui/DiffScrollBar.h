#ifndef DIFFSCROLLBAR_H
#define DIFFSCROLLBAR_H

#include <QScrollBar>
#include <QPainter>
#include "../core/DiffEngine.h"

class DiffScrollBar : public QScrollBar {
    Q_OBJECT

public:
    explicit DiffScrollBar(Qt::Orientation orientation, QWidget* parent = nullptr);
    
    void setDiff(const DiffEngine::DiffResult& diff);
    void setLineCount(int lineCount);
    
    void clearDiff();

protected:
    void paintEvent(QPaintEvent* event) override;
    void resizeEvent(QResizeEvent* event) override;

private:
    void paintDiffOverview();
    
    DiffEngine::DiffResult m_diff;
    int m_lineCount;
    
    // Colors for different change types
    QColor m_unchangedColor;
    QColor m_insertedColor;
    QColor m_deletedColor;
    QColor m_modifiedColor;
};

#endif // DIFFSCROLLBAR_H