//
// Created by Antonio2 on 02/01/26.
//
#include "static_eval.h"
#include "psqt.h"
#include "pawn_eval.h"
#include <bit>




// more Advacend evalutation function using PeSTO + intelligent evaluation of pawns
Score static_evaluation(const chess_board& b)
{
    psqt::SplitScore s = psqt::split(b);
    const psqt::SplitScore p = pawn_eval::split(b);

    s.mg += p.mg;
    s.eg += p.eg;

    const int mg_phase = psqt::phase(b);
    const int eg_phase = psqt::MAX_PHASE - mg_phase;

    return (s.mg * mg_phase + s.eg * eg_phase + (psqt::MAX_PHASE / 2)) / psqt::MAX_PHASE;
}