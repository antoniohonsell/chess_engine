//
// Created by alex on 30.11.25.
//

#ifndef CHESS_BOARD_H
#define CHESS_BOARD_H
#include <array>
#include <cstdint>
#include <vector>


enum class PromotionPiece {
    None,
    Queen,
    Rook,
    Bishop,
    Knight
};

class chess_board {

public:

    explicit chess_board(std::pmr::vector<uint64_t> board, std::pmr::vector<char> promos) ;

    void print() const;

    void print_queens() const;

private:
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

    std::array<std::uint64_t*, 12> piece_moves{
        &white_pawns, &white_rooks, &white_knights, &white_bishops,
        &white_queens, &white_king,
        &black_pawns, &black_rooks, &black_knights, &black_bishops,
        &black_queens, &black_king
    };

    void make_a_move(std::uint64_t from, std::uint64_t to, char promotion);
    bool promote_pawn(std::uint64_t from, std::uint64_t to, char promotion);
    void move_piece_simple(std::uint64_t from, std::uint64_t to) const ;
};



#endif //CHESS_BOARD_H
