// MEMBER 5
#include "Search.h"
std::optional<TTEntry> TranspositionTable::probe(std::uint64_t key) const {
    // TODO M5: return the entry only if its key matches.
    (void)key;
    return std::nullopt;
}
void TranspositionTable::store(const TTEntry& e) {
    // TODO M5: index by key; choose a replacement rule.
    (void)e;
}
