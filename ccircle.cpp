#include "ccircle.h"
#include <QPainter>

CCircle::CCircle(QPointF center) : m_center(center)
{
}

bool CCircle::contains(QPointF point) const
{
    const QPointF delta = point - m_center;
    return QPointF::dotProduct(delta, delta) <= Radius * Radius;
}

void CCircle::draw(QPainter &painter) const
{
    painter.save();
    if (m_selected) {
        painter.setPen(QPen(Qt::red, 3));
        painter.setBrush(QColor(255, 200, 200));
    } else {
        painter.setPen(QPen(Qt::black, 1));
        painter.setBrush(QColor(200, 220, 255));
    }
    painter.drawEllipse(m_center, Radius, Radius);
    painter.restore();
}
