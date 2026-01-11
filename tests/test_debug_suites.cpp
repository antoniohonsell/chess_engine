// tests/test_debug_suites.cpp

#include "../third_party/doctest_repo/doctest/doctest.h"
#include <memory_resource>
#include "../chess_board.h"

static chess_board make_start_board() {
    std::pmr::vector<uint64_t> moves;
    std::pmr::vector<char> promos;
    return chess_board{moves, promos};
}

TEST_CASE("Debug suite: knight move generation (no crash)") {
    auto b = make_start_board();
    DOCTEST_CHECK_NOTHROW(b.test_knight_generation());
}

TEST_CASE("Debug suite: king move generation (no crash)") {
    auto b = make_start_board();
    DOCTEST_CHECK_NOTHROW(b.test_king_generation());
}

TEST_CASE("Debug suite: rook move generation (no crash)") {
    auto b = make_start_board();
    DOCTEST_CHECK_NOTHROW(b.test_rook_generation());
}

TEST_CASE("Debug suite: bishop move generation (no crash)") {
    auto b = make_start_board();
    DOCTEST_CHECK_NOTHROW(b.test_bishop_generation());
}

TEST_CASE("Debug suite: queen move generation (no crash)") {
    auto b = make_start_board();
    DOCTEST_CHECK_NOTHROW(b.test_queen_generation());
}

TEST_CASE("Debug suite: white pawn promotion (no crash)") {
    auto b = make_start_board();
    DOCTEST_CHECK_NOTHROW(b.test_white_pawn_promotion());
}

TEST_CASE("Debug suite: black pawn promotion (no crash)") {
    auto b = make_start_board();
    DOCTEST_CHECK_NOTHROW(b.test_black_pawn_promotion());
}

TEST_CASE("Debug suite: complex position (no crash)") {
    auto b = make_start_board();
    DOCTEST_CHECK_NOTHROW(b.test_complex_position());
}
