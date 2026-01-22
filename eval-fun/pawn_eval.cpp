//
// Created by Antonio2 on 22/01/26.
//

#include "pawn_eval.h"
#include <bit>

namespace pawn_eval {

static inline int pc(uint64_t bb) { return int(std::popcount(bb)); }

// Reasonable starter values (tune later)
static inline constexpr Score PASSED_MG[8]  = {0,  5, 10, 20, 35, 55, 80, 0};
static inline constexpr Score PASSED_EG[8]  = {0, 10, 20, 35, 55, 80,120, 0};

static inline constexpr Score ISOLATED_MG = 12;
static inline constexpr Score ISOLATED_EG =  6;

static inline constexpr Score DOUBLED_MG  =  8;
static inline constexpr Score DOUBLED_EG  =  4;

psqt::SplitScore split(const chess_board& b)
{
    psqt::SplitScore out{};

    const uint64_t wp = b.white_pawns;
    const uint64_t bp = b.black_pawns;

    // --- Passed pawns ---
    const uint64_t bp_front = south_fill(bp);
    const uint64_t bp_front_adj = bp_front | adjacent_files(bp_front);
    const uint64_t white_passed = wp & ~bp_front_adj;

    const uint64_t wp_front = north_fill(wp);
    const uint64_t wp_front_adj = wp_front | adjacent_files(wp_front);
    const uint64_t black_passed = bp & ~wp_front_adj;

    // score white passed
    for (uint64_t bbp = white_passed; bbp; bbp &= bbp - 1) {
        const int sq = __builtin_ctzll(bbp);
        const int r = sq / 8;                 // 0..7 (a1..h8)
        out.mg += PASSED_MG[r];
        out.eg += PASSED_EG[r];
    }

    // score black passed (mirror by rank, subtract since white POV)
    for (uint64_t bbp = black_passed; bbp; bbp &= bbp - 1) {
        const int sq = __builtin_ctzll(bbp);
        const int r = sq / 8;
        const int mirrored = 7 - r;
        out.mg -= PASSED_MG[mirrored];
        out.eg -= PASSED_EG[mirrored];
    }

    // --- Doubled + isolated pawns (file-based, cheap) ---
    for (int f = 0; f < 8; ++f) {
        const uint64_t fileMask = FILE_A << f;
        const uint64_t adjMask = adjacent_files(fileMask);

        const int wcnt = pc(wp & fileMask);
        if (wcnt > 1) { // penalty per extra pawn
            out.mg -= DOUBLED_MG * (wcnt - 1);
            out.eg -= DOUBLED_EG * (wcnt - 1);
        }
        if (wcnt > 0 && (wp & adjMask) == 0) { // no friendly pawn on adjacent files
            out.mg -= ISOLATED_MG * wcnt;
            out.eg -= ISOLATED_EG * wcnt;
        }

        const int bcnt = pc(bp & fileMask);
        if (bcnt > 1) {
            out.mg += DOUBLED_MG * (bcnt - 1); // black weaknesses benefit white
            out.eg += DOUBLED_EG * (bcnt - 1);
        }
        if (bcnt > 0 && (bp & adjMask) == 0) {
            out.mg += ISOLATED_MG * bcnt;
            out.eg += ISOLATED_EG * bcnt;
        }
    }

    return out;
}

} // namespace pawn_eval
