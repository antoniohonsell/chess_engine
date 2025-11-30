//
// Created by alex on 30.11.25.
//

#include "chess_board.h"

#include <cstdio>


chess_board::chess_board() {
    white_pawns |= 1 << a2;
    white_pawns |= 1 << b2;
    white_pawns |= 1 << c2;
    white_pawns |= 1 << d2;
    white_pawns |= 1 << e2;
    white_pawns |= 1 << f2;
    white_pawns |= 1 << g2;
    white_pawns |= 1 << h2;

    black_pawns |= 1ULL << a7;
    black_pawns |= 1ULL << b7;
    black_pawns |= 1ULL << c7;
    black_pawns |= 1ULL << d7;
    black_pawns |= 1ULL << e7;
    black_pawns |= 1ULL << f7;
    black_pawns |= 1ULL << g7;
    black_pawns |= 1ULL << h7;


}


void chess_board::print() {
    std::uint64_t board = 0;
    board |= white_pawns;
    board |= white_rooks;
    board |= white_knights;
    board |= white_bishops;
    board |= white_queens;
    board |= white_king;
    board |= black_pawns;
    board |= black_rooks;
    board |= black_knights;
    board |= black_bishops;
    board |= black_queens;
    board |= black_king;

    std::uint64_t num = sizeof(board) * 8;
    for (std::uint64_t i = 1; i <= num; ++i) {
        std::printf("%d", (int)((board >> (num - i)) & 1));
    }

}
