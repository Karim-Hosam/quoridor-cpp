#include "GameController.h"
#include "rules/Rules.h"
#include <QTimer>

namespace {
constexpr int SPECTATOR_MOVE_DELAY_MS = 350;
}

GameController::~GameController() {
    for (QThread* t : findChildren<QThread*>()) t->wait();
}
void GameController::newGame(std::optional<Level> playerOneAI, std::optional<Level> playerTwoAI) {
    ++game;
    current = GameState{};
    history.clear();
    aiPlayers[0] = playerOneAI ? std::shared_ptr<Player>(makePlayer(*playerOneAI)) : nullptr;
    aiPlayers[1] = playerTwoAI ? std::shared_ptr<Player>(makePlayer(*playerTwoAI)) : nullptr;
    emit changed();
    if (aiThinking()) scheduleAi();
}
bool GameController::humanMove(const Move& m) {
    if (aiThinking() || current.winner() >= 0 || !Rules::isLegal(current, m)) return false;
    play(m);
    return true;
}
void GameController::play(const Move& m) {
    history.push_back(current);
    current.apply(m);
    emit changed();
    if (aiThinking()) scheduleAi();
}
void GameController::scheduleAi() {
    if (!aiThinking()) return;
    if (!aiVsAi()) {
        startAi();
        return;
    }

    const int id = game;
    QTimer::singleShot(SPECTATOR_MOVE_DELAY_MS, this, [this, id] {
        if (id == game && aiThinking()) startAi();
    });
}
void GameController::startAi() {
    if (aiRunning || !aiThinking()) return;
    aiRunning = true;
    auto result = std::make_shared<Move>();
    auto deadline = Clock::now() + std::chrono::milliseconds(1800);
    QThread* t = QThread::create([result, deadline, player = aiPlayers[current.turn], s = current, past = history] {
        *result = player->chooseMove(s, past, deadline);
    });
    t->setParent(this);
    connect(t, &QThread::finished, this, [this, t, result, id = game] {
        t->deleteLater();
        aiRunning = false;
        if (id != game) {
            if (aiThinking()) scheduleAi();
            return;
        }
        Move m = *result;
        if (!Rules::isLegal(current, m)) m = Rules::legalMoves(current).front();   // safety net
        play(m);
    });
    t->start();
}
