//
// Created by Antonio2 on 31/12/25.
//

#ifndef CHESS_ENGINE_MIN_MAX_H
#define CHESS_ENGINE_MIN_MAX_H
#include "../chess_board.h"
#include "static_eval.h"
#include "search_time.h"


constexpr Score SCORE_INF  = 30000;
constexpr Score SCORE_MATE = 29000;
constexpr Score SCORE_DRAW = 0;

static bool is_in_check(const chess_board& pos, bool white);

Score min_max(chess_board& board, int depth, Score alpha, Score beta, bool player, SearchLimits& lim);

move_t find_best_move(chess_board& pos, int depth, Score alpha, Score beta, bool whiteToMove);

move_t find_best_move_timed(chess_board& pos, bool whiteToMove, int maxDepth, int time_ms);




#endif //CHESS_ENGINE_MIN_MAX_H