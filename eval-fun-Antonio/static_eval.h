//
// Created by Antonio2 on 02/01/26.
//

#ifndef CHESS_ENGINE_STATIC_EVAL_H
#define CHESS_ENGINE_STATIC_EVAL_H
#include "../chess_board.h"


using Score = int32_t;

static inline Score pc(uint64_t bb);

Score static_evaluation(chess_board& b);




#endif //CHESS_ENGINE_STATIC_EVAL_H