#include "SaveLoad.h"
#include "rules/Rules.h"
#include <fstream>
#include <sstream>
#include <string>

namespace {

bool parseWalls(const std::string& line, bool horizontal, GameState& s) {
    std::istringstream in(line);
    std::string tag;
    int count = 0;
    if (!(in >> tag) || tag != (horizontal ? "hWalls" : "vWalls") || !(in >> count) || count < 0 || count > 64)
        return false;

    bool seen[8][8] = {};
    for (int i = 0; i < count; ++i) {
        int row = -1, col = -1;
        if (!(in >> row >> col) || row < 0 || row >= 8 || col < 0 || col >= 8 || seen[row][col])
            return false;
        seen[row][col] = true;
        (horizontal ? s.hWalls : s.vWalls)[row][col] = true;
    }
    int extra = 0;
    return !(in >> extra);
}

bool consistentWalls(const GameState& s) {
    int wallCount = 0;
    for (int row = 0; row < 8; ++row)
        for (int col = 0; col < 8; ++col) {
            if (s.hWalls[row][col] && s.vWalls[row][col]) return false;
            if (s.hWalls[row][col] && col > 0 && s.hWalls[row][col - 1]) return false;
            if (s.vWalls[row][col] && row > 0 && s.vWalls[row - 1][col]) return false;
            if (s.hWalls[row][col]) ++wallCount;
            if (s.vWalls[row][col]) ++wallCount;
        }
    return s.wallsLeft[0] >= 0 && s.wallsLeft[0] <= 10 &&
           s.wallsLeft[1] >= 0 && s.wallsLeft[1] <= 10 &&
           s.wallsLeft[0] + s.wallsLeft[1] == 20 - wallCount;
}

bool validState(const GameState& s) {
    for (int p = 0; p < 2; ++p)
        if (s.row[p] < 0 || s.row[p] >= 9 || s.col[p] < 0 || s.col[p] >= 9)
            return false;
    if (s.row[0] == s.row[1] && s.col[0] == s.col[1]) return false;
    if (s.row[0] == 0 && s.row[1] == 8) return false;
    if (s.turn < 0 || s.turn > 1) return false;
    if (!consistentWalls(s)) return false;
    return !PathFinder::shortestPath(s, 0).empty() &&
           !PathFinder::shortestPath(s, 1).empty();
}

} // namespace

bool SaveLoad::saveGame(const GameState& s, const std::string& path) {
    if (!validState(s)) return false;
    std::ofstream out(path);
    if (!out) return false;
    out << "QUORIDOR 1\n";
    out << "turn " << s.turn << '\n';
    out << "pawns " << s.row[0] << ' ' << s.col[0] << ' ' << s.row[1] << ' ' << s.col[1] << '\n';
    out << "wallsLeft " << s.wallsLeft[0] << ' ' << s.wallsLeft[1] << '\n';

    for (bool horizontal : {true, false}) {
        int count = 0;
        for (int row = 0; row < 8; ++row)
            for (int col = 0; col < 8; ++col)
                if ((horizontal ? s.hWalls : s.vWalls)[row][col]) ++count;
        out << (horizontal ? "hWalls " : "vWalls ") << count;
        for (int row = 0; row < 8; ++row)
            for (int col = 0; col < 8; ++col)
                if ((horizontal ? s.hWalls : s.vWalls)[row][col])
                    out << ' ' << row << ' ' << col;
        out << '\n';
    }
    return static_cast<bool>(out);
}

bool SaveLoad::loadGame(const std::string& path, GameState& out) {
    std::ifstream in(path);
    if (!in) return false;

    std::string line;
    auto nextLine = [&]() { return static_cast<bool>(std::getline(in, line)) ? line : std::string(); };
    if (nextLine() != "QUORIDOR 1") return false;

    GameState state;
    std::istringstream turnIn(nextLine());
    std::string tag;
    if (!(turnIn >> tag) || tag != "turn" || !(turnIn >> state.turn) || state.turn < 0 || state.turn > 1)
        return false;
    std::string extra;
    if (turnIn >> extra) return false;

    std::istringstream pawnsIn(nextLine());
    if (!(pawnsIn >> tag) || tag != "pawns" ||
        !(pawnsIn >> state.row[0] >> state.col[0] >> state.row[1] >> state.col[1]))
        return false;
    if (pawnsIn >> extra) return false;
    for (int p = 0; p < 2; ++p)
        if (state.row[p] < 0 || state.row[p] >= 9 || state.col[p] < 0 || state.col[p] >= 9)
            return false;
    if (state.row[0] == state.row[1] && state.col[0] == state.col[1]) return false;

    std::istringstream stockIn(nextLine());
    if (!(stockIn >> tag) || tag != "wallsLeft" ||
        !(stockIn >> state.wallsLeft[0] >> state.wallsLeft[1]))
        return false;
    if (stockIn >> extra) return false;
    for (int p = 0; p < 2; ++p)
        if (state.wallsLeft[p] < 0 || state.wallsLeft[p] > 10) return false;

    if (!parseWalls(nextLine(), true, state)) return false;
    if (!parseWalls(nextLine(), false, state)) return false;
    std::string trailing;
    if (std::getline(in, trailing)) return false;

    if (!validState(state)) return false;

    out = state;
    return true;
}
