#ifndef DIFFSCROLLBAR_H
#define DIFFSCROLLBAR_H

#include <QScrollBar>
#include "../core/DiffEngine.h"

class DiffScrollBar : public QScrollBar {
    Q_OBJECT

public:
    explicit DiffScrollBar(Qt::Orientation orientation, QWidget* parent = nullptr);
    
    void setDiff(const DiffEngine::DiffResult& diff);

private:
    DiffEngine::DiffResult m_diff;
    void paintEvent(QPaintEvent* event) override;
};

#endif // DIFFSCROLLBAR_H