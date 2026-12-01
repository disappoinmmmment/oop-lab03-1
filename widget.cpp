#include "widget.h"
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QResizeEvent>

Widget::Widget(QWidget *parent) : QWidget(parent)
{
    setWindowTitle("ЛР 3.1 — Круги на форме");
    resize(800, 600);
    setMinimumSize(200, 150);
    setFocusPolicy(Qt::StrongFocus);
}

void Widget::paintEvent(QPaintEvent *)
{
    QPainter painter(this);
    painter.setRenderHint(QPainter::Antialiasing);
    painter.fillRect(rect(), Qt::white);
    for (MyStorage<CCircle>::Index i = 0; i < m_storage.getCount(); ++i)
        m_storage.getObject(i).draw(painter);
}

void Widget::mousePressEvent(QMouseEvent *event)
{
    if (event->button() != Qt::LeftButton)
        return;

    bool multi = event->modifiers().testFlag(Qt::ControlModifier);
#ifdef Q_OS_MACOS
    multi = multi || event->modifiers().testFlag(Qt::MetaModifier);
#endif
    const QPointF point = event->position();
    if (!multi)
        clearSelection();

    bool hit = false;
    for (MyStorage<CCircle>::Index i = 0; i < m_storage.getCount(); ++i) {
        CCircle &circle = m_storage.getObject(i);
        if (circle.contains(point)) {
            circle.setSelected(!circle.isSelected());
            hit = true;
        }
    }

    if (!hit)
        m_storage.add(CCircle(point));

    update();
}

void Widget::keyPressEvent(QKeyEvent *event)
{
    if (event->key() == Qt::Key_Delete || event->key() == Qt::Key_Backspace) {
        deleteSelected();
        update();
    } else {
        QWidget::keyPressEvent(event);
    }
}

void Widget::resizeEvent(QResizeEvent *event)
{
    QWidget::resizeEvent(event);
    update();
}

void Widget::clearSelection()
{
    for (MyStorage<CCircle>::Index i = 0; i < m_storage.getCount(); ++i)
        m_storage.getObject(i).setSelected(false);
}

void Widget::deleteSelected()
{
    // Обратный обход сохраняет индексы ещё не проверенных элементов.
    for (auto i = m_storage.getCount(); i > 0; --i) {
        if (m_storage.getObject(i - 1).isSelected())
            m_storage.remove(i - 1);
    }
}
