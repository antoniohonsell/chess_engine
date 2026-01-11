//
// Created by alex on 11.01.26.
//

#include <memory_resource>
#include <vector>
#include "../chess_board.h"
#include "../third_party/doctest_repo/doctest/doctest.h"


static uint64_t perft(chess_board& b, int depth, bool white_to_move) {
    if (depth == 0) return 1;

    b.generate_all_moves();
    const auto& moves = white_to_move ? b.white_moves : b.black_moves;


    uint64_t nodes = 0;
    for (const auto& mv : moves) {
        auto undo = b.do_move(mv);
        nodes += perft(b, depth - 1, !white_to_move);
        b.undo_move(undo);
    }
    return nodes;
}

TEST_CASE("Perft start position (depth 1-2)") {
    std::pmr::vector<uint64_t> moves;
    std::pmr::vector<char> promos;
    chess_board b(moves, promos);

    CHECK(perft(b, 1, true) == 20);
    CHECK(perft(b, 2, true) == 400);
    CHECK(perft(b, 3, true) == 8902);
}


TEST_CASE("Perft divide startpos depth 3") {
    std::pmr::vector<uint64_t> moves;
    std::pmr::vector<char> promos;
    chess_board b(moves, promos);

    b.perft_divide(3, true);
}