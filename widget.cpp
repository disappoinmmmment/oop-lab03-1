#include "widget.h"
#include <QKeyEvent>
#include <QMouseEvent>
#include <QPainter>
#include <QResizeEvent>
#include <vector>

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

    const auto modifiers = event->modifiers();
    const bool control = modifiers.testFlag(Qt::ControlModifier);
#ifdef Q_OS_MACOS
    // В Qt на macOS ControlModifier означает ⌘, а MetaModifier — физический Ctrl.
    const bool selectOverlap = control;
    const bool multi = selectOverlap || modifiers.testFlag(Qt::MetaModifier);
#else
    constexpr bool selectOverlap = false;
    const bool multi = control;
#endif
    const QPointF point = event->position();
    if (!multi)
        clearSelection();

    std::vector<CCircle *> hits;
    bool select = false;
    // Последний нарисованный круг находится сверху.
    for (auto i = m_storage.getCount(); i > 0; --i) {
        CCircle &circle = m_storage.getObject(i - 1);
        if (!circle.contains(point))
            continue;

        hits.push_back(&circle);
        select = select || !circle.isSelected();
        if (!selectOverlap)
            break;
    }

    if (hits.empty())
        m_storage.add(CCircle(point));
    else {
        for (CCircle *circle : hits)
            circle->setSelected(select);
    }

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
