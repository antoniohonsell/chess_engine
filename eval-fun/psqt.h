//
// Created by Antonio2 on 16/01/26.
//

#ifndef CHESS_ENGINE_PSQT_H
#define CHESS_ENGINE_PSQT_H

#include <array>
#include <cstdint>
#include "../chess_board.h"

using Score = int32_t;

namespace psqt {

    enum Piece : int {
        PAWN = 0,
        KNIGHT = 1,
        BISHOP = 2,
        ROOK = 3,
        QUEEN = 4,
        KING = 5,
        PIECE_NB = 6
    };

    // PeSTO convention: max phase = 24 (both sides: N+B+R+Q weighted)
    inline constexpr int MAX_PHASE = 24;

    // Material values used by PeSTO for MG/EG (in centipawns).
    extern const std::array<Score, PIECE_NB> MG_VALUE;
    extern const std::array<Score, PIECE_NB> EG_VALUE;

    // Phase weights used by PeSTO (P=0, N=1, B=1, R=2, Q=4, K=0).
    extern const std::array<int, PIECE_NB> PHASE_WEIGHT;

    // PSQT values (from White perspective, indexed by 0..63 = a1..h8).
    extern const std::array<std::array<Score, 64>, PIECE_NB> MG_PSQ;
    extern const std::array<std::array<Score, 64>, PIECE_NB> EG_PSQ;

    inline constexpr int flip_sq(int sq) { return sq ^ 56; }

    struct SplitScore {
        Score mg = 0; // middlegame score, white POV
        Score eg = 0; // endgame score, white POV
    };

    // Returns game phase in [0..MAX_PHASE]
    int phase(const chess_board& b);

    // Returns {mg, eg} for (white - black), including MG/EG material values + PSQT.
    SplitScore split(const chess_board& b);

    // Returns blended tapered score (white POV).
    Score tapered(const chess_board& b);

}



#endif //CHESS_ENGINE_PSQT_H