//
// Created by Antonio2 on 31/12/25.
//

#include "min_max.h"


Score min_max(chess_board& pos, int depth, bool whiteToMove)
{
    if (depth == 0)
    {
        return static_evaluation(pos);
    }
    // 1 for player White
    // 0 for player Black
    if (whiteToMove)
    {
        pos.generate_white_moves();
    }
    else { pos.generate_black_moves(); }

    const auto& moves = whiteToMove ? pos.white_moves : pos.black_moves;

    if (moves.empty())
    {
        return static_evaluation(pos);
    }

    Score best = whiteToMove ? - SCORE_INF : + SCORE_INF;

    for (const move_t& move : moves)
    {
        undo_t u = pos.do_move(move);

        Score child = min_max(pos, depth - 1, !whiteToMove);
        pos.undo_move(u);
        if (whiteToMove) best = std::max(best, child);
        else             best = std::min(best, child);
    }
    return best;
}


Score negamax(chess_board& pos, int depth, Score alpha, Score beta, int color /* +1 white, -1 black */)
{
    return 0;
}