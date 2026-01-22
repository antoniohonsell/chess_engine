#ifndef CHESS_ENGINE_PAWN_EVAL_H
#define CHESS_ENGINE_PAWN_EVAL_H

#include <cstdint>
#include "psqt.h"          // psqt::SplitScore, Score
#include "../chess_board.h"

namespace pawn_eval {

    inline constexpr uint64_t FILE_A = 0x0101010101010101ULL;
    inline constexpr uint64_t FILE_H = 0x8080808080808080ULL;

    static inline uint64_t north_fill(uint64_t bb) {
        bb |= bb << 8;
        bb |= bb << 16;
        bb |= bb << 32;
        return bb;
    }

    static inline uint64_t south_fill(uint64_t bb) {
        bb |= bb >> 8;
        bb |= bb >> 16;
        bb |= bb >> 32;
        return bb;
    }

    static inline uint64_t adjacent_files(uint64_t bb) {
        return ((bb & ~FILE_A) >> 1) | ((bb & ~FILE_H) << 1);
    }

    // Pawn-structure term, returned as {mg, eg} in white POV.
    psqt::SplitScore split(const chess_board& b);

} // namespace pawn_eval

#endif // CHESS_ENGINE_PAWN_EVAL_H
