//
// Created by Antonio2 on 31/12/25.
//

#ifndef CHESS_ENGINE_MIN_MAX_H
#define CHESS_ENGINE_MIN_MAX_H
#include "../chess_board.h"
#include "static_eval.h"


constexpr Score SCORE_INF  = 30000;
constexpr Score SCORE_MATE = 29000;
constexpr Score SCORE_DRAW = 0;


Score min_max(chess_board& board, int depth, Score alpha, Score beta, bool player);
// still to implement negamax
Score negamax(chess_board& pos, int depth, Score alpha, Score beta, int color /* +1 white, -1 black */);

move_t find_best_move(chess_board& pos, int depth, Score alpha, Score beta, bool whiteToMove);




#endif //CHESS_ENGINE_MIN_MAX_H