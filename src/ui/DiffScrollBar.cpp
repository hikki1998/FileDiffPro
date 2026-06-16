#include "DiffScrollBar.h"
#include <QPainter>
#include <QPaintEvent>

DiffScrollBar::DiffScrollBar(Qt::Orientation orientation, QWidget* parent)
    : QScrollBar(orientation, parent)
{
}

void DiffScrollBar::setDiff(const DiffEngine::DiffResult& diff) {
    m_diff = diff;
    update();
}

void DiffScrollBar::paintEvent(QPaintEvent* event) {
    QScrollBar::paintEvent(event);
    
    // TODO: Draw diff overview
    QPainter painter(this);
    // Draw colored regions for changes
}