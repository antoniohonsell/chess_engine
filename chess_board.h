//
// Created by alex on 30.11.25.
//

#ifndef CHESS_BOARD_H
#define CHESS_BOARD_H
#include <cstdint>
#include <vector>


class chess_board {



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
