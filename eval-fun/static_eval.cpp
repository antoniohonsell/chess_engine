//
// Created by Antonio2 on 02/01/26.
//
#include "static_eval.h"
#include "psqt.h"
#include <bit>

static inline Score pc(uint64_t bb) {
    return static_cast<Score>(std::popcount(bb));
}


// more Advacend evalutation function using PeSTO
Score static_evaluation(const chess_board& b)
{
    Score score = psqt::tapered(b);

    return score;
}