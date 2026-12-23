// Keep these checks active in the project's default Release build.
#ifdef NDEBUG
#undef NDEBUG
#endif
#include "core/SaveLoad.h"
#include "rules/Rules.h"
#include <cassert>
#include <algorithm>
#include <filesystem>
#include <fstream>

bool has(const std::vector<Move>& moves, Move m) {
    return std::find(moves.begin(), moves.end(), m) != moves.end();
}
int main() {
    GameState s;
    assert(Rules::pawnMoves(s).size() == 3);
    assert(PathFinder::distance(s,0) == 8);
    assert(Rules::wallMoves(s).size() == 128);
    assert(Rules::isLegal(s,{MoveType::HWall,7,4}));
    s.hWalls[7][4]=true;
    assert(!has(Rules::pawnMoves(s),{MoveType::Pawn,7,4}));
    assert(!Rules::isLegal(s,{MoveType::VWall,7,4}));
    assert(!Rules::isLegal(s,{MoveType::HWall,7,3}));
    assert(PathFinder::distance(s,0) > 8);
    GameState jump;
    jump.row[0]=4;jump.col[0]=4;jump.row[1]=3;jump.col[1]=4;
    assert(has(Rules::pawnMoves(jump),{MoveType::Pawn,2,4}));
    assert(!has(Rules::pawnMoves(jump),{MoveType::Pawn,3,4}));
    jump.hWalls[2][4]=true;
    assert(!has(Rules::pawnMoves(jump),{MoveType::Pawn,2,4}));
    assert(has(Rules::pawnMoves(jump),{MoveType::Pawn,3,3}));
    assert(has(Rules::pawnMoves(jump),{MoveType::Pawn,3,5}));
    jump.vWalls[3][3] = true;
    assert(!Rules::isLegal(jump, {MoveType::Pawn, 3, 3}));
    assert(Rules::isLegal(jump, {MoveType::Pawn, 3, 5}));

    GameState edge;
    edge.row[0] = 1;
    assert(Rules::isLegal(edge, {MoveType::Pawn, 0, 3}));
    assert(Rules::isLegal(edge, {MoveType::Pawn, 0, 5}));
    edge.hWalls[0][4] = true;
    assert(!Rules::isLegal(edge, {MoveType::Pawn, 0, 3}));
    assert(!Rules::isLegal(edge, {MoveType::Pawn, 0, 5}));

    for (int p = 0; p < 2; ++p) {
        // The horizontal wall leaves one exit from a two-square corner.
        // The vertical wall would close it without crossing or overlapping.
        GameState corner;
        corner.col[p] = 0;
        int row = p == 0 ? 7 : 0;
        Move exitWall{MoveType::VWall, row, 1};
        assert(Rules::isLegal(corner, exitWall));
        corner.hWalls[row][0] = true;
        assert(PathFinder::distance(corner, p) == 10);
        assert(!Rules::isLegal(corner, exitWall));
        assert(!has(Rules::wallMoves(corner), exitWall));
        corner.vWalls[row][1] = true;
        assert(PathFinder::shortestPath(corner, p).empty());
        assert(PathFinder::distance(corner, 1 - p) == 8);

        GameState finish;
        finish.turn = p;
        finish.row[p] = p == 0 ? 1 : 7;
        finish.col[p] = 2;
        Move win{MoveType::Pawn, GameState::goalRow(p), 2};
        assert(Rules::isLegal(finish, win));
        finish.apply(win);
        assert(finish.winner() == p);
        assert(PathFinder::distance(finish, p) == 0);
        assert(Rules::legalMoves(finish).empty());
        assert(!Rules::isLegal(finish, {MoveType::HWall, 2, 2}));
    }

    GameState board;
    assert(Rules::legalMoves(board).size() == 131);
    assert(!Rules::isLegal(board, {MoveType::Pawn, 7, 3}));
    assert(!Rules::isLegal(board, {MoveType::Pawn, 9, 4}));
    assert(!Rules::isLegal(board, {MoveType::VWall, -1, 0}));
    assert(!Rules::isLegal(board, {MoveType::HWall, 7, 8}));
    auto path = PathFinder::shortestPath(board, 0);
    auto step = board.apply({MoveType::Pawn, 7, 4});
    assert(PathFinder::shortestPath(board, 0) == Path(path.begin() + 1, path.end()));
    board.undo(step);
    assert(board.paths[0] == path);
    auto wall = board.apply({MoveType::VWall, 3, 4});
    assert(board.turn == 1 && board.wallsLeft[0] == 9);
    assert(!Rules::isLegal(board, {MoveType::VWall, 4, 4}));
    assert(Rules::isLegal(board, {MoveType::VWall, 5, 4}));
    board.undo(wall);
    assert(board.turn == 0 && board.wallsLeft[0] == 10 && !board.vWalls[3][4]);
    board.wallsLeft[0] = 0;
    assert(Rules::wallMoves(board).empty());
    assert(!Rules::isLegal(board, {MoveType::HWall, 0, 0}));
    assert(Rules::legalMoves(board).size() == 3);

    const auto savePath = std::filesystem::temp_directory_path() / "quoridor-save-test.txt";
    GameState saved;
    for (const Move& m : {Move{MoveType::HWall, 2, 3}, Move{MoveType::VWall, 4, 5},
                          Move{MoveType::Pawn, 7, 4}, Move{MoveType::Pawn, 1, 4}}) {
        assert(Rules::isLegal(saved, m));
        saved.apply(m);
    }
    assert(SaveLoad::saveGame(saved, savePath.string()));
    GameState loaded;
    assert(SaveLoad::loadGame(savePath.string(), loaded));
    assert(loaded.turn == saved.turn);
    assert(loaded.row[0] == saved.row[0] && loaded.col[0] == saved.col[0]);
    assert(loaded.row[1] == saved.row[1] && loaded.col[1] == saved.col[1]);
    assert(loaded.wallsLeft[0] == saved.wallsLeft[0] && loaded.wallsLeft[1] == saved.wallsLeft[1]);
    for (int r = 0; r < 8; ++r)
        for (int c = 0; c < 8; ++c) {
            assert(loaded.hWalls[r][c] == saved.hWalls[r][c]);
            assert(loaded.vWalls[r][c] == saved.vWalls[r][c]);
        }
    assert(Rules::legalMoves(loaded).size() == Rules::legalMoves(saved).size());
    assert(PathFinder::distance(loaded, 0) == PathFinder::distance(saved, 0));

    {
        std::ofstream bad(savePath);
        bad << "QUORIDOR 1\nturn 0\npawns 8 4 0 4\nwallsLeft 10 10\nhWalls 1 3 3\nvWalls 1 3 3\n";
    }
    assert(!SaveLoad::loadGame(savePath.string(), loaded));
    {
        std::ofstream bad(savePath);
        bad << "QUORIDOR 1\nturn 0\npawns 8 4 0 4\nwallsLeft 10 10\nhWalls 2 3 3 3 3\nvWalls 0\n";
    }
    assert(!SaveLoad::loadGame(savePath.string(), loaded));
    {
        std::ofstream bad(savePath);
        bad << "QUORIDOR 1\nturn 0 trailing\npawns 8 4 0 4\nwallsLeft 10 10\nhWalls 0\nvWalls 0\n";
    }
    assert(!SaveLoad::loadGame(savePath.string(), loaded));
    {
        std::ofstream bad(savePath);
        bad << "QUORIDOR 1\nturn 0\npawns 8 4 0 4\nwallsLeft 9 9\nhWalls 0\nvWalls 0\n";
    }
    assert(!SaveLoad::loadGame(savePath.string(), loaded));
    assert(!SaveLoad::loadGame(savePath.string() + ".missing", loaded));
    std::filesystem::remove(savePath);
    return 0;
}
