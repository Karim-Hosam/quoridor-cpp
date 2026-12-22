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

    // Keep the turn and wall counts visible while explaining a rejected click.
    auto* feedback = new QLabel(statusBar());
    statusBar()->addPermanentWidget(feedback);
    auto* dismiss = new QTimer(feedback);
    dismiss->setSingleShot(true);
    connect(dismiss, &QTimer::timeout, feedback, &QLabel::clear);
    connect(board, &BoardWidget::moveRejected, this, [=](MoveType type) {
        feedback->setText(type == MoveType::Pawn
            ? tr("Invalid move. Choose a marked square.")
            : tr("You cannot place a wall here."));
        dismiss->start(2500);
    });

    connect(reset, &QPushButton::clicked, this, [=] {
        int i = mode->currentIndex();
        controller->newGame(i == 0 ? std::nullopt : std::optional<Level>(static_cast<Level>(i - 1)));
    });
    connect(controller, &GameController::changed, this, [=] {
        const GameState& s = controller->state();
        dismiss->stop();
        feedback->clear();
        // TODO M2: clearer turn, thinking and winner messages.
        statusBar()->showMessage(s.winner() >= 0 ? QString("Player %1 wins").arg(s.winner() + 1)
            : QString("Turn: player %1 | walls %2 / %3").arg(s.turn + 1).arg(s.wallsLeft[0]).arg(s.wallsLeft[1]));
    });
    controller->newGame(std::nullopt);
}
