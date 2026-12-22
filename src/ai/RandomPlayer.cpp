// MEMBER 3
#include "Players.h"
#include "rules/Rules.h"

Move RandomPlayer::chooseMove(GameState s, const std::vector<GameState>&, Clock::time_point) {
    // TODO M3: uniformly random legal move, using rng.
    return Rules::legalMoves(s).front();
}
