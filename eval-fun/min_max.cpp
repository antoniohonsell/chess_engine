//
// Created by Antonio2 on 31/12/25.
//

#include "min_max.h"
#include <algorithm>
#include <stdexcept>
#include "../tables.h"
#include "../constants_generator.h"
#include "search_time.h"
#include <utility>


// Quiescence search


static inline bool is_noisy_move(const chess_board& pos, const move_t& m, bool whiteToMove)
{
    // Promotions and en-passant are always "noisy".
    if (m.promotion_piece != NO_PROMOTION) return true;

    const int to_sq = std::to_underlying(m.to);
    const uint64_t to_bb = 1ULL << to_sq;
    const uint64_t enemy = whiteToMove ? pos.black_pieces : pos.white_pieces;

    // Any capture is noisy.
    return (enemy & to_bb) != 0ULL;
}

static Score quiesce(chess_board& pos, Score alpha, Score beta, bool whiteToMove, SearchLimits& lim, int ply)
{
    check_time(lim);
    pos.update_check_pin_masks();

    const bool in_check = whiteToMove ? pos.white_in_check : pos.black_in_check;

    // Detect terminal positions (mate/stalemate) in quiescence too.
    std::vector<move_t> moves;
    if (whiteToMove) pos.generate_white_moves(moves);
    else             pos.generate_black_moves(moves);

    if (moves.empty()) {
        if (in_check) {
            const Score mate = SCORE_MATE - ply;   // earlier mate => larger magnitude
            return whiteToMove ? -mate : +mate;    // side to move is checkmated
        }
        return SCORE_DRAW; // stalemate
    }

    // If in check, we must search *all* evasions (not just captures).
    if (in_check) {
        Score best = whiteToMove ? -SCORE_INF : +SCORE_INF;

        for (const move_t& move : moves) {
            undo_t u = pos.do_move(move);
            Score child = quiesce(pos, alpha, beta, !whiteToMove, lim, ply + 1);
            pos.undo_move(u);

            if (whiteToMove) {
                best = std::max(best, child);
                alpha = std::max(alpha, best);
            } else {
                best = std::min(best, child);
                beta = std::min(beta, best);
            }

            if (alpha >= beta) break;
        }
        return best;
    }

    // Stand-pat (no forced continuation).
    const Score stand_pat = static_evaluation(pos);

    if (whiteToMove) {
        if (stand_pat >= beta) return beta;
        alpha = std::max(alpha, stand_pat);
    } else {
        if (stand_pat <= alpha) return alpha;
        beta = std::min(beta, stand_pat);
    }

    // Search only "noisy" moves: captures + promotions (+ en-passant).
    for (const move_t& move : moves) {
        if (!is_noisy_move(pos, move, whiteToMove)) continue;

        undo_t u = pos.do_move(move);
        Score child = quiesce(pos, alpha, beta, !whiteToMove, lim, ply + 1);
        pos.undo_move(u);

        if (whiteToMove) alpha = std::max(alpha, child);
        else             beta  = std::min(beta, child);

        if (alpha >= beta) break;
    }

    return whiteToMove ? alpha : beta;
}


// True if the side's king is currently attacked by the opponent.
static bool is_in_check(const chess_board& pos, bool white)
{
    const uint64_t kbb = white ? pos.white_king : pos.black_king;
    if (!kbb) return true; // there is no king: illegal / losing

    const int ksq = __builtin_ctzll(kbb);

    // Pawn attacks
    constexpr uint64_t FILE_A = 0x0101010101010101ULL;
    constexpr uint64_t FILE_H = 0x8080808080808080ULL;

    if (white) {
        // black pawns attack "down": (>>7, >>9)
        const uint64_t black_attacks =
            ((pos.black_pawns & ~FILE_H) >> 7) |
            ((pos.black_pawns & ~FILE_A) >> 9);

        if (black_attacks & kbb) return true;
    } else {
        // white pawns attack "up": (<<7, <<9)
        const uint64_t white_attacks =
            ((pos.white_pawns & ~FILE_A) << 7) |
            ((pos.white_pawns & ~FILE_H) << 9);

        if (white_attacks & kbb) return true;
    }

    // Knight attacks
    const uint64_t enemy_knights = white ? pos.black_knights : pos.white_knights;
    if (enemy_knights & knight[ksq]) return true;

    // King adjacency
    const uint64_t enemy_king = white ? pos.black_king : pos.white_king;
    if (enemy_king & king[ksq]) return true;

    // Sliding attacks (by diagonals) : bishops and queens
    {
        const uint64_t occ = pos.general_occupancy & constants_generator::bmask(ksq);
        const uint64_t hash = occ * bishop_magic[ksq];
        const int shift = 64 - constants_generator::bishop_bits[ksq];
        const uint64_t idx = hash >> shift;
        const uint64_t attacks = bishop_table[ksq][idx];

        const uint64_t enemy_bq = white
            ? (pos.black_bishops | pos.black_queens)
            : (pos.white_bishops | pos.white_queens);

        if (attacks & enemy_bq) return true;
    }

    // Sliding attacks: rooks and queens (files/ranks)
    {
        const uint64_t occ = pos.general_occupancy & constants_generator::rmask(ksq);
        const uint64_t hash = occ * rook_magic[ksq];
        const int shift = 64 - constants_generator::rook_bits[ksq];
        const uint64_t idx = hash >> shift;
        const uint64_t attacks = rook_table[ksq][idx];

        const uint64_t enemy_rq = white
            ? (pos.black_rooks | pos.black_queens)
            : (pos.white_rooks | pos.white_queens);

        if (attacks & enemy_rq) return true;
    }

    return false;
}

// The following function allows me to check whether after making the move
// our king is still attacked, then I consider the move to be  illegal.
static std::vector<move_t> filter_legal_moves(chess_board& pos, const std::vector<move_t>& moves, bool whiteToMove)
{
    std::vector<move_t> legal;
    legal.reserve(moves.size());

     for (const move_t& m : moves) {
         undo_t u = pos.do_move(m);

         // If after making the move our king is still attacked, the move is illegal.
         const bool illegal = is_in_check(pos, whiteToMove);

         pos.undo_move(u);

         if (!illegal) legal.push_back(m);
    }
    return legal;
}


Score min_max(chess_board& pos, int depth, Score alpha, Score beta, bool whiteToMove, SearchLimits& lim)
{
    check_time(lim);
    pos.update_check_pin_masks();

    std::vector<move_t> moves = {};
    if (whiteToMove)
    {
        pos.generate_white_moves(moves);
    }
    else {pos.generate_black_moves(moves); }
    // Copy to avoid recursion overwriting the container we're iterating.
    // commented out filter_legal_moves becasue it was TOOOOOO EXPENSIVE
    // moves = filter_legal_moves(pos, moves, whiteToMove);

    if (moves.empty())
    {
        const bool in_check = whiteToMove ? pos.white_in_check : pos.black_in_check;
        if (in_check)
        {
            // checkmate
            return whiteToMove ? - (SCORE_MATE + depth) : + SCORE_MATE + depth;
        }
        // stalemate
        return SCORE_DRAW;
    }

    if (depth == 0)
    {
        return quiesce(pos, alpha, beta, whiteToMove, lim, 0);
    }

    Score best = whiteToMove ? - SCORE_INF : + SCORE_INF;

    for (const move_t& move : moves)
    {
        undo_t u = pos.do_move(move);

        Score child = min_max(pos, depth - 1, alpha, beta, !whiteToMove, lim);
        pos.undo_move(u);
        if (whiteToMove)
        {
            best = std::max(best, child);
            alpha = std::max(alpha, best);
        }
        else
        {
            best = std::min(best, child);
            beta = std::min(beta, best);
        }
        if (alpha >= beta)
        {
            // pruning
            break;
        }
    }
    return best;
}

// this new version uses iterative deepening:

move_t find_best_move_timed(chess_board& pos, bool whiteToMove, int maxDepth, int time_ms)
{
    SearchLimits lim;
    lim.deadline = std::chrono::steady_clock::now() + std::chrono::milliseconds(time_ms);
    lim.check_mask = 1023;

    std::vector<move_t> moves;
    pos.update_check_pin_masks();
    if (whiteToMove) pos.generate_white_moves(moves);
    else             pos.generate_black_moves(moves);

    if (moves.empty()) throw std::runtime_error("No legal moves");
    move_t global_best_move = moves[0];

    try {
        for (int depth = 1; depth <= maxDepth; ++depth) {

            if (depth > 1) {
                for (auto it = moves.begin(); it != moves.end(); ++it) {
                    if (it->from == global_best_move.from && it->to == global_best_move.to) {
                        std::iter_swap(moves.begin(), it);
                        break;
                    }
                }
            }

            move_t current_depth_best_move = moves[0];
            Score current_depth_best_score = whiteToMove ? -SCORE_INF : +SCORE_INF;

            for (const move_t& move : moves) {
                check_time(lim);

                undo_t u = pos.do_move(move);
                Score val = min_max(pos, depth - 1, -SCORE_INF, +SCORE_INF, !whiteToMove, lim);
                pos.undo_move(u);

                if (whiteToMove) {
                    if (val > current_depth_best_score) {
                        current_depth_best_score = val;
                        current_depth_best_move = move;
                    }
                } else {
                    if (val < current_depth_best_score) {
                        current_depth_best_score = val;
                        current_depth_best_move = move;
                    }
                }
            }

            global_best_move = current_depth_best_move;
        }
    }
    catch (const SearchTimeout&) {
        return global_best_move;
    }

    return global_best_move;
}
