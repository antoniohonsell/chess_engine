//
// Created by alex on 30.11.25.
//

#include "chess_board.h"

#include "printing.h"
#include <utility>
#include "enumSquare.h"


chess_board::chess_board(std::pmr::vector<uint64_t> board){
    using enum enumSquare;
    white_pawns |= 1ULL << std::to_underlying(a2);
    white_pawns |= 1ULL << std::to_underlying(b2);
    white_pawns |= 1ULL << std::to_underlying(c2);
    white_pawns |= 1ULL << std::to_underlying(d2);
    white_pawns |= 1ULL << std::to_underlying(e2);
    white_pawns |= 1ULL << std::to_underlying(f2);
    white_pawns |= 1ULL << std::to_underlying(g2);
    white_pawns |= 1ULL << std::to_underlying(h2);

    black_pawns |= 1ULL << std::to_underlying(a7);
    black_pawns |= 1ULL << std::to_underlying(b7);
    black_pawns |= 1ULL << std::to_underlying(c7);
    black_pawns |= 1ULL << std::to_underlying(d7);
    black_pawns |= 1ULL << std::to_underlying(e7);
    black_pawns |= 1ULL << std::to_underlying(f7);
    black_pawns |= 1ULL << std::to_underlying(g7);
    black_pawns |= 1ULL << std::to_underlying(h7);

    white_rooks |= 1ULL << std::to_underlying(a1);
    white_rooks |= 1ULL << std::to_underlying(h1);

    black_rooks |= 1ULL << std::to_underlying(a8);
    black_rooks |= 1ULL << std::to_underlying(h8);

    white_knights |= 1ULL << std::to_underlying(b1);
    white_knights |= 1ULL << std::to_underlying(g1);

    black_knights |= 1ULL << std::to_underlying(b8);
    black_knights |= 1ULL << std::to_underlying(g8);

    white_bishops |= 1ULL << std::to_underlying(c1);
    white_bishops |= 1ULL << std::to_underlying(f1);

    black_bishops |= 1ULL << std::to_underlying(c8);
    black_bishops |= 1ULL << std::to_underlying(f8);

    white_queens |= 1ULL << std::to_underlying(d1);
    black_queens |= 1ULL << std::to_underlying(d8);

    white_king |= 1ULL << std::to_underlying(e1);
    black_king |= 1ULL << std::to_underlying(e8);

    for (size_t i = 0; i < board.size(); i=i+2) {
        make_a_move(board[i], board[i+1]);
    }
}


void chess_board::print() const {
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

    printing::printing_board(board);

}

void chess_board::make_a_move(std::uint64_t from, std::uint64_t to) {
    for (std::uint64_t* piece_move : piece_moves) {
        std::uint64_t mask = *piece_move & from;
        if (mask != 0) {
            *piece_move &= ~from;
            *piece_move |= to;
            break;
        }
    }
}
