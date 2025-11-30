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

    white_rooks |= 1ULL << a1;
    white_rooks |= 1ULL << h1;

    black_rooks |= 1ULL << a8 | 1ULL << h8;

    white_knights |= 1ULL << b1 | 1ULL << g1;
    black_knights |= 1ULL << b8 | 1ULL << g8;

    white_bishops |= 1ULL << c1 | 1ULL << f1;
    black_bishops |= 1ULL << c8 | 1ULL << f8;

    white_queens |= 1ULL << d1;
    black_queens |= 1ULL << d8;

    white_king |= 1ULL << e1;
    black_king |= 1ULL << e8;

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
        if ((i-1)%8 ==0) {
            std::printf("\n");
        }
        std::printf("%d", (int)((board >> (num - i)) & 1));
    }

}
