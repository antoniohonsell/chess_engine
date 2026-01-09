//
// Created by Antonio2 on 31/12/25.
//

#include "min_max.h"
#include <algorithm>
#include <stdexcept>
#include "../tables.h"
#include "../constants_generator.h"
#include "search_time.h"

// True if the side's king is currently attacked by the opponent.
static bool is_in_check(const chess_board& pos, bool white)
{
    const uint64_t kbb = white ? pos.white_king : pos.black_king;
    if (!kbb) return true; // there is no king: illegal / losing

    const int ksq = __builtin_ctzll(kbb);

    // Pawn attacks (reverse - attack trick)
    if (white) {
        if (pos.black_pawns & white_pawn[ksq]) return true;
    } else {
        if (pos.white_pawns & black_pawn[ksq]) return true;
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

    if (whiteToMove)
    {
        pos.generate_white_moves();
    }
    else {pos.generate_black_moves(); }
    // Copy to avoid recursion overwriting the container we're iterating.
    std::vector<move_t> moves = whiteToMove ? pos.white_moves : pos.black_moves;
    moves = filter_legal_moves(pos, moves, whiteToMove);

    if (moves.empty())
    {
        if (is_in_check(pos, whiteToMove))
        {
            // checkmate
            return whiteToMove ? - (SCORE_MATE + depth) : + SCORE_MATE + depth;
        }
        // stalemate
        return SCORE_DRAW;
    }

    if (depth == 0)
    {
        return static_evaluation(pos);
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
    lim.deadline   = std::chrono::steady_clock::now() + std::chrono::milliseconds(time_ms);
    lim.check_mask = 1023; // optional: check every 1024 nodes instead of 2048

    // Emergency fallback: at least one legal move
    pos.update_check_pin_masks();
    if (whiteToMove) pos.generate_white_moves();
    else            pos.generate_black_moves();
    std::vector<move_t> moves = whiteToMove ? pos.white_moves : pos.black_moves;
    moves = filter_legal_moves(pos, moves, whiteToMove);
    if (moves.empty()) throw std::runtime_error("No legal moves");

    move_t best_move = moves[0];

    for (int depth = 1; depth <= maxDepth; ++depth) {
        move_t depth_best = best_move;
        Score depth_best_score = whiteToMove ? -SCORE_INF : +SCORE_INF;

        for (const move_t& child : moves) {
            try {
                // optional extra root check (cheap)
                check_time(lim);

                undo_t u = pos.do_move(child);
                Score s = min_max(pos, depth - 1, -SCORE_INF, +SCORE_INF, !whiteToMove, lim);
                pos.undo_move(u);

                if ((whiteToMove && s > depth_best_score) || (!whiteToMove && s < depth_best_score)) {
                    depth_best_score = s;
                    depth_best = child;
                }
            } catch (const SearchTimeout&) {
                // Return best move found so far at this depth
                return depth_best;
            }
        }

        // Depth completed: commit
        best_move = depth_best;
    }

    return best_move;
}



// old version without iterative deepening:
/*
move_t find_best_move(chess_board& pos, int depth, Score alpha, Score beta, bool whiteToMove)
{
    pos.update_check_pin_masks();

    if (whiteToMove)
    {
        pos.generate_white_moves();
    }
    else {pos.generate_black_moves(); }

    std::vector<move_t> moves = whiteToMove ? pos.white_moves : pos.black_moves;
    moves = filter_legal_moves(pos, moves, whiteToMove);

    if (moves.empty())
    {
        if (is_in_check(pos, whiteToMove)) throw std::runtime_error("Checkmate");
        else                               throw std::runtime_error("Stalemate");
    }

    move_t best_move = moves[0];
    Score best_score = whiteToMove ? - SCORE_INF : + SCORE_INF;

    for (const move_t& child : moves)
    {
        undo_t u = pos.do_move(child);
        Score child_score = min_max(pos, depth - 1, alpha, beta, !whiteToMove);
        pos.undo_move(u);
        if (whiteToMove && child_score > best_score)
        {
            best_move = child;
            best_score = child_score;
            alpha = std::max(alpha, best_score);

        }
        else if ( !whiteToMove && child_score < best_score)
        {
            best_move = child;
            best_score = child_score;
            beta = std::min(beta, best_score);
        }
        if (alpha >= beta)
        {
            // pruning
            break;
        }
    }
    return best_move;
}
*/