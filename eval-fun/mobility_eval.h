//
// Created by Antonio2 on 23/01/26.
//

#ifndef CHESS_ENGINE_MOBILITY_EVAL_H
#define CHESS_ENGINE_MOBILITY_EVAL_H

#include <cstdint>
#include "psqt.h"
#include "../chess_board.h"


namespace mobility_eval {

    // Mobility term, returned as {mg, eg} in white POV.
    psqt::SplitScore split(const chess_board& b);

}

#endif //CHESS_ENGINE_MOBILITY_EVAL_H