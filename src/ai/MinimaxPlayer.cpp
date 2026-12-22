// MEMBER 4
#include "Evaluator.h"
#include "Players.h"
#include "rules/Rules.h"

Move MinimaxPlayer::chooseMove(GameState s, const std::vector<GameState>&, Clock::time_point) {
    // TODO M4: plain minimax to 'depth' with apply/undo. Count stats.nodes.
    return Rules::legalMoves(s).front();
}
