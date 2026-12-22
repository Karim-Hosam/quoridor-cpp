#pragma once
// MEMBER 5 interface
#include "core/GameState.h"
#include <cstdint>
#include <optional>

namespace Zobrist { std::uint64_t hash(const GameState& s); }

enum class Bound { Exact, Lower, Upper };
struct TTEntry { std::uint64_t key = 0; int depth = -1, score = 0; Bound bound = Bound::Exact; Move best; };

class TranspositionTable {
public:
    std::optional<TTEntry> probe(std::uint64_t key) const;
    void store(const TTEntry& e);
private:
    std::vector<TTEntry> entries = std::vector<TTEntry>(1 << 20);
};
class MoveOrderer {
public:
    void order(const GameState& s, std::vector<Move>& moves, std::optional<Move> tableMove, int ply);
    void recordCutoff(const Move& m, int depth, int ply);
private:
    Move killers[64][2] = {};
    int history[3][9][9] = {};
};
namespace CandidateWalls { std::vector<Move> generate(const GameState& s); }
