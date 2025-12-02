//
// Created by kryst on 01.12.2025.
//

#ifndef CHESS_ENGINE_CONSTANT_MOVES_GENERATOR_H
#define CHESS_ENGINE_CONSTANT_MOVES_GENERATOR_H

#include <array>
#include <cstdint>


//TODO: Implement singleton pattern for this class (very niche)
class constant_moves_generator {

public:
    std::array<uint64_t, 64> white_pawn = {};
    std::array<uint64_t, 64> black_pawn = {};
    std::array<uint64_t, 64> knight = {};
    std::array<uint64_t, 64> rook = {};
    std::array<uint64_t, 64> bishop = {};
    std::array<uint64_t, 64> queen = {};
    std::array<uint64_t, 64> king = {};

    constant_moves_generator();

private:
    void generate_white_p();
    void generate_black_p();
    void generate_pawn();
    void generate_knight();
    void generate_rook();
    void generate_bishop();
    void generate_queen();
    void generate_king();
};


#endif //CHESS_ENGINE_CONSTANT_MOVES_GENERATOR_H