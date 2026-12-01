#pragma once

#include "ccircle.h"
#include "mystorage.h"
#include <QWidget>

class Widget : public QWidget
{
public:
    explicit Widget(QWidget *parent = nullptr);

protected:
    void paintEvent(QPaintEvent *) override;
    void mousePressEvent(QMouseEvent *event) override;
    void keyPressEvent(QKeyEvent *event) override;
    void resizeEvent(QResizeEvent *event) override;

private:
    CCircle *topCircleAt(QPointF point);
    void clearSelection();
    void deleteSelected();

    MyStorage<CCircle> m_storage;
};
