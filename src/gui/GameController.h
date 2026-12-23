#pragma once
// Coordinates turns and background AI requests.
#include "ai/AI.h"
#include <array>
#include <QObject>
#include <QThread>
#include <optional>

class GameController : public QObject {
    Q_OBJECT
public:
    using QObject::QObject;
    ~GameController() override;
    const GameState& state() const { return current; }
    bool aiThinking() const { return aiPlayers[current.turn] && current.winner() < 0; }
    bool aiVsAi() const { return aiPlayers[0] && aiPlayers[1]; }
    bool aiBusy() const { return aiRunning; }
    bool aiPaused() const { return aiPausedFlag; }
    void setAiPaused(bool paused);
    bool canUndo() const { return !history.empty() && !aiRunning; }
    bool canRedo() const { return !redoStack.empty() && !aiRunning; }
    void newGame(std::optional<Level> playerOneAI, std::optional<Level> playerTwoAI = std::nullopt);
    bool humanMove(const Move& m);              // false if not allowed
    bool undo();
    bool redo();
    void load(const GameState& state);
signals:
    void changed();
private:
    void play(const Move& m);
    void invalidateAi();
    void scheduleAi();
    void startAi();
    GameState current;
    std::vector<GameState> history;
    std::vector<GameState> redoStack;
    std::array<std::shared_ptr<Player>, 2> aiPlayers;
    bool aiRunning = false;
    bool aiPausedFlag = false;
    int game = 0;
};
