#include "ccircle.h"
#include <QPainter>

namespace {
constexpr qreal SelectedOutlineWidth = 3.0;
}

CCircle::CCircle(QPointF center) : m_center(center)
{
}

bool CCircle::contains(QPointF point) const
{
    // Учитываем обводку при щелчке по пересечению границ двух кругов.
    constexpr qreal hitRadius = Radius + SelectedOutlineWidth / 2;
    const QPointF delta = point - m_center;
    return QPointF::dotProduct(delta, delta) <= hitRadius * hitRadius;
}

void CCircle::draw(QPainter &painter) const
{
    painter.save();
    if (m_selected) {
        painter.setPen(QPen(Qt::red, SelectedOutlineWidth));
        painter.setBrush(QColor(255, 200, 200));
    } else {
        painter.setPen(QPen(Qt::black, 1));
        painter.setBrush(QColor(200, 220, 255));
    }
    painter.drawEllipse(m_center, Radius, Radius);
    painter.restore();
}
