//
// Created by Antonio2 on 23/01/26.
//

#include "mobility_eval.h"
#include <bit>      // std::popcount
#include <cstdint>

namespace mobility_eval
{
    static inline int pc(uint64_t bb) { return int(std::popcount(bb)); }

    // File masks for le64 (a1 = bit0, h8 = bit63)
    static inline constexpr uint64_t FILE_A = 0x0101010101010101ULL;
    static inline constexpr uint64_t FILE_B = 0x0202020202020202ULL;
    static inline constexpr uint64_t FILE_G = 0x4040404040404040ULL;
    static inline constexpr uint64_t FILE_H = 0x8080808080808080ULL;

    static inline uint64_t knight_attacks_from_sq(int sq)
    {
        const uint64_t n = 1ULL << sq;

        const uint64_t notA  = ~FILE_A;
        const uint64_t notH  = ~FILE_H;
        const uint64_t notAB = ~(FILE_A | FILE_B);
        const uint64_t notGH = ~(FILE_G | FILE_H);

        // 1-step horizontal shifts
        const uint64_t l1 = (n & notA) >> 1;
        const uint64_t r1 = (n & notH) << 1;
        // 2-step horizontal shifts
        const uint64_t l2 = (n & notAB) >> 2;
        const uint64_t r2 = (n & notGH) << 2;

        const uint64_t h1 = l1 | r1;
        const uint64_t h2 = l2 | r2;

        // Combine with vertical shifts
        return (h1 << 16) | (h1 >> 16) | (h2 << 8) | (h2 >> 8);
    }

    // Starter weights (centipawns per reachable square). Tune later.
    // Keep queen mobility small to avoid over-valuing early queen moves.
    static inline constexpr Score N_MOB_MG = 4;
    static inline constexpr Score N_MOB_EG = 4;

    static inline constexpr Score B_MOB_MG = 4;
    static inline constexpr Score B_MOB_EG = 4;

    static inline constexpr Score R_MOB_MG = 2;
    static inline constexpr Score R_MOB_EG = 3;

    static inline constexpr Score Q_MOB_MG = 1;
    static inline constexpr Score Q_MOB_EG = 2;

    psqt::SplitScore split(const chess_board& b)
    {
        psqt::SplitScore out{};

        const uint64_t occ  = b.general_occupancy;
        const uint64_t wOcc = b.white_pieces;
        const uint64_t bOcc = b.black_pieces;

        // --- Knights ---
        for (uint64_t bb = b.white_knights; bb; bb &= bb - 1) {
            const int sq = __builtin_ctzll(bb);
            const uint64_t attacks = knight_attacks_from_sq(sq) & ~wOcc;
            const int m = pc(attacks);
            out.mg += N_MOB_MG * m;
            out.eg += N_MOB_EG * m;
        }
        for (uint64_t bb = b.black_knights; bb; bb &= bb - 1) {
            const int sq = __builtin_ctzll(bb);
            const uint64_t attacks = knight_attacks_from_sq(sq) & ~bOcc;
            const int m = pc(attacks);
            out.mg -= N_MOB_MG * m;
            out.eg -= N_MOB_EG * m;
        }

        // --- Bishops ---
        for (uint64_t bb = b.white_bishops; bb; bb &= bb - 1) {
            const int sq = __builtin_ctzll(bb);
            const uint64_t attacks = b.get_slider_attack_bitboard(sq, occ, true) & ~wOcc;
            const int m = pc(attacks);
            out.mg += B_MOB_MG * m;
            out.eg += B_MOB_EG * m;
        }
        for (uint64_t bb = b.black_bishops; bb; bb &= bb - 1) {
            const int sq = __builtin_ctzll(bb);
            const uint64_t attacks = b.get_slider_attack_bitboard(sq, occ, true) & ~bOcc;
            const int m = pc(attacks);
            out.mg -= B_MOB_MG * m;
            out.eg -= B_MOB_EG * m;
        }

        // --- Rooks ---
        for (uint64_t bb = b.white_rooks; bb; bb &= bb - 1) {
            const int sq = __builtin_ctzll(bb);
            const uint64_t attacks = b.get_slider_attack_bitboard(sq, occ, false) & ~wOcc;
            const int m = pc(attacks);
            out.mg += R_MOB_MG * m;
            out.eg += R_MOB_EG * m;
        }
        for (uint64_t bb = b.black_rooks; bb; bb &= bb - 1) {
            const int sq = __builtin_ctzll(bb);
            const uint64_t attacks = b.get_slider_attack_bitboard(sq, occ, false) & ~bOcc;
            const int m = pc(attacks);
            out.mg -= R_MOB_MG * m;
            out.eg -= R_MOB_EG * m;
        }

        // --- Queens ---
        for (uint64_t bb = b.white_queens; bb; bb &= bb - 1) {
            const int sq = __builtin_ctzll(bb);
            const uint64_t attacks =
                (b.get_slider_attack_bitboard(sq, occ, true) |
                 b.get_slider_attack_bitboard(sq, occ, false)) & ~wOcc;
            const int m = pc(attacks);
            out.mg += Q_MOB_MG * m;
            out.eg += Q_MOB_EG * m;
        }
        for (uint64_t bb = b.black_queens; bb; bb &= bb - 1) {
            const int sq = __builtin_ctzll(bb);
            const uint64_t attacks =
                (b.get_slider_attack_bitboard(sq, occ, true) |
                 b.get_slider_attack_bitboard(sq, occ, false)) & ~bOcc;
            const int m = pc(attacks);
            out.mg -= Q_MOB_MG * m;
            out.eg -= Q_MOB_EG * m;
        }

        return out;
    }
}