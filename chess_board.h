//
// Created by alex on 30.11.25.
//

#ifndef CHESS_BOARD_H
#define CHESS_BOARD_H
#include <cstdint>
#include <vector>


class chess_board {


    enum enumSquare {
        a1, b1, c1, d1, e1, f1, g1, h1,
        a2, b2, c2, d2, e2, f2, g2, h2,
        a3, b3, c3, d3, e3, f3, g3, h3,
        a4, b4, c4, d4, e4, f4, g4, h4,
        a5, b5, c5, d5, e5, f5, g5, h5,
        a6, b6, c6, d6, e6, f6, g6, h6,
        a7, b7, c7, d7, e7, f7, g7, h7,
        a8, b8, c8, d8, e8, f8, g8, h8
      };

public:
    std::uint64_t white_pawns = 0;
    std::uint64_t white_rooks = 0;
    std::uint64_t white_knights = 0;
    std::uint64_t white_bishops = 0;
    std::uint64_t white_queens = 0;
    std::uint64_t white_king = 0;

    std::uint64_t black_pawns = 0;
    std::uint64_t black_rooks = 0;
    std::uint64_t black_knights = 0;
    std::uint64_t black_bishops = 0;
    std::uint64_t black_queens = 0;
    std::uint64_t black_king = 0;

    std::vector<uint64_t> piece_moves = {white_pawns, white_rooks, white_knights, white_bishops, white_queens, white_king, black_pawns, black_rooks, black_knights, black_bishops, black_queens, black_king};

    chess_board();

    void print();

    void make_a_move();

private:



};



#endif //CHESS_BOARD_H
