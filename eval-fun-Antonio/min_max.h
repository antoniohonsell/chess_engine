//
// Created by Antonio2 on 31/12/25.
//

#ifndef CHESS_ENGINE_MIN_MAX_H
#define CHESS_ENGINE_MIN_MAX_H
#include "../chess_board.h"

using Score = uint32_t;

constexpr Score SCORE_INF  = 30000;
constexpr Score SCORE_MATE = 29000;
constexpr Score SCORE_DRAW = 0;


Score static_evaluation(chess_board& board);

Score min_max(chess_board& board, int depth, bool player);




#endif //CHESS_ENGINE_MIN_MAX_H