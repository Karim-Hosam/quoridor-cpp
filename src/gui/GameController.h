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
    void newGame(std::optional<Level> playerOneAI, std::optional<Level> playerTwoAI = std::nullopt);
    bool humanMove(const Move& m);              // false if not allowed
signals:
    void changed();
private:
    void play(const Move& m);
    void scheduleAi();
    void startAi();
    GameState current;
    std::vector<GameState> history;
    std::array<std::shared_ptr<Player>, 2> aiPlayers;
    bool aiRunning = false;
    int game = 0;
};
