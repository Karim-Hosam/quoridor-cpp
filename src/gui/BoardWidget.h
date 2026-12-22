#pragma once
// MEMBER 2
#include "GameController.h"
#include <QWidget>

class BoardWidget : public QWidget {
public:
    explicit BoardWidget(GameController* c, QWidget* parent = nullptr) : QWidget(parent), controller(c) {
        setMinimumSize(600, 600);
        setMouseTracking(true);
    }
protected:
    void paintEvent(QPaintEvent*) override;
    void mousePressEvent(QMouseEvent*) override;
    void mouseMoveEvent(QMouseEvent*) override;
private:
    GameController* controller;
    std::optional<Move> preview;
};
