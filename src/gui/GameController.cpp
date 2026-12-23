#include "GameController.h"
#include "rules/Rules.h"
#include <QTimer>

namespace {
constexpr int SPECTATOR_MOVE_DELAY_MS = 350;
}

GameController::~GameController() {
    for (QThread* t : findChildren<QThread*>()) t->wait();
}
void GameController::invalidateAi() {
    ++game;
    for (QThread* t : findChildren<QThread*>()) t->wait();
    aiRunning = false;
}
void GameController::setAiPaused(bool paused) {
    if (paused == aiPausedFlag) return;
    aiPausedFlag = paused;
    invalidateAi();
    emit changed();
    if (!paused && aiThinking()) scheduleAi();
}
void GameController::newGame(std::optional<Level> playerOneAI, std::optional<Level> playerTwoAI) {
    aiPausedFlag = false;
    invalidateAi();
    current = GameState{};
    history.clear();
    redoStack.clear();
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
bool GameController::undo() {
    if (!canUndo()) return false;
    invalidateAi();
    redoStack.push_back(current);
    current = history.back();
    history.pop_back();
    emit changed();
    if (aiThinking()) scheduleAi();
    return true;
}
bool GameController::redo() {
    if (!canRedo()) return false;
    invalidateAi();
    history.push_back(current);
    current = redoStack.back();
    redoStack.pop_back();
    emit changed();
    if (aiThinking()) scheduleAi();
    return true;
}
void GameController::load(const GameState& state) {
    invalidateAi();
    current = state;
    history.clear();
    redoStack.clear();
    emit changed();
    if (aiThinking()) scheduleAi();
}
void GameController::play(const Move& m) {
    history.push_back(current);
    redoStack.clear();
    current.apply(m);
    emit changed();
    if (aiThinking()) scheduleAi();
}
void GameController::scheduleAi() {
    if (aiPausedFlag || !aiThinking()) return;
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
    if (aiPausedFlag || aiRunning || !aiThinking()) return;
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
        if (id != game) return;
        Move m = *result;
        if (!Rules::isLegal(current, m)) m = Rules::legalMoves(current).front();   // safety net
        play(m);
    });
    t->start();
}
