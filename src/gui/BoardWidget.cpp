// MEMBER 2
#include "BoardWidget.h"
#include <QMouseEvent>
#include <QPainter>

void BoardWidget::paintEvent(QPaintEvent*) {
    // TODO M2: squares, walls, pawns, valid-move highlights (Rules::pawnMoves) and wall preview.
    QPainter p(this);
    p.drawText(20, 20, "Board not implemented yet");
}
void BoardWidget::mousePressEvent(QMouseEvent* e) {
    // TODO M2: turn the click into a Move, call controller->humanMove, show a message if false.
    (void)e; (void)controller;
}
void BoardWidget::mouseMoveEvent(QMouseEvent* e) {
    // TODO M2: set preview and call update().
    (void)e;
}
