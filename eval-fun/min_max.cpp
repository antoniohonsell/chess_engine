//
// Created by Antonio2 on 31/12/25.
//

#include "min_max.h"
#include <algorithm>
#include <stdexcept>

Score min_max(chess_board& pos, int depth, Score alpha, Score beta, bool whiteToMove)
{
    if (depth == 0)
    {
        return static_evaluation(pos);
    }

    pos.update_all_pin_masks();

    if (whiteToMove)
    {
        pos.generate_white_moves();
    }
    else {pos.generate_black_moves(); }
    // Copy to avoid recursion overwriting the container we're iterating.
    std::vector<move_t> moves = whiteToMove ? pos.white_moves : pos.black_moves;

    if (moves.empty())
    {
        return static_evaluation(pos);
    }

    Score best = whiteToMove ? - SCORE_INF : + SCORE_INF;

    for (const move_t& move : moves)
    {
        undo_t u = pos.do_move(move);

        Score child = min_max(pos, depth - 1, alpha, beta, !whiteToMove);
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

// maybe implement a Negamax function

move_t find_best_move(chess_board& pos, int depth, Score alpha, Score beta, bool whiteToMove)
{
    pos.update_all_pin_masks();

    if (whiteToMove)
    {
        pos.generate_white_moves();
    }
    else {pos.generate_black_moves(); }

    std::vector<move_t> moves = whiteToMove ? pos.white_moves : pos.black_moves;
    if (moves.empty())
    {
        // no legal moves
        throw std::runtime_error("No moves available");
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
