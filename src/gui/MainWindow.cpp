// MEMBER 2: wiring works already; style and extend it.
#include "MainWindow.h"
#include "BoardWidget.h"
#include <QtWidgets>

MainWindow::MainWindow() {
    auto* controller = new GameController(this);
    auto* board = new BoardWidget(controller);
    auto* mode = new QComboBox;
    mode->addItems({"Human", "Random", "Easy", "Medium", "Hard"});
    auto* reset = new QPushButton("New game");
    auto* bar = addToolBar("game");
    bar->addWidget(mode);
    bar->addWidget(reset);
    setCentralWidget(board);
    connect(reset, &QPushButton::clicked, this, [=] {
        int i = mode->currentIndex();
        controller->newGame(i == 0 ? std::nullopt : std::optional<Level>(static_cast<Level>(i - 1)));
    });
    connect(controller, &GameController::changed, this, [=] {
        const GameState& s = controller->state();
        // TODO M2: clearer turn, thinking, invalid-move and winner messages.
        statusBar()->showMessage(s.winner() >= 0 ? QString("Player %1 wins").arg(s.winner() + 1)
            : QString("Turn: player %1 | walls %2 / %3").arg(s.turn + 1).arg(s.wallsLeft[0]).arg(s.wallsLeft[1]));
        board->update();
    });
    controller->newGame(std::nullopt);
}
