#pragma once

#include <QPointF>

class QPainter;

class CCircle
{
public:
    explicit CCircle(QPointF center);
    void draw(QPainter &painter) const;
    bool contains(QPointF point) const;
    bool isSelected() const { return m_selected; }
    void setSelected(bool selected) { m_selected = selected; }

private:
    static constexpr int Radius = 50;
    QPointF m_center;
    bool m_selected = false;
};
