// MEMBER 5
#include "Search.h"
#include "rules/Rules.h"
std::vector<Move> CandidateWalls::generate(const GameState& s) {
    // TODO M5: legal walls near pawns, existing walls and shortest paths.
    return Rules::wallMoves(s);
}
