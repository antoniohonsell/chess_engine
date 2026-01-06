//
// Created by Antonio2 on 02/01/26.
//
#include "static_eval.h"
#include <bit>

static inline Score pc(uint64_t bb) {
    return static_cast<Score>(std::popcount(bb));
}


// first simple static_evaluation function
Score static_evaluation(const chess_board& b)
{
    constexpr Score PAWN   = 100;
    constexpr Score KNIGHT = 320;
    constexpr Score BISHOP = 330;
    constexpr Score ROOK   = 500;
    constexpr Score QUEEN  = 900;

    Score score = 0;
    // white
    score += pc(b.white_pawns)*PAWN;
    score += pc(b.white_knights)*KNIGHT;
    score += pc(b.white_bishops)*BISHOP;
    score += pc(b.white_rooks)*ROOK;
    score += pc(b.white_queens)*QUEEN;

    // black
    score -= pc(b.black_pawns)*PAWN;
    score -= pc(b.black_knights)*KNIGHT;
    score -= pc(b.black_bishops)*BISHOP;
    score -= pc(b.black_rooks)*ROOK;
    score -= pc(b.black_queens)*QUEEN;

    if (pc(b.white_bishops) >= 2) score += 30;
    if (pc(b.black_bishops) >= 2) score -= 30;

    return score;
}