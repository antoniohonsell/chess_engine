//
// Created by kryst on 01.12.2025.
//

#ifndef CHESS_ENGINE_CONSTANT_MOVES_GENERATOR_H
#define CHESS_ENGINE_CONSTANT_MOVES_GENERATOR_H

#include <array>
#include <cstdint>


// ONLY CALL ONE TIME!!!!!!!!!!
class constant_moves_generator {
    // meant to be used as singleton
    // USAGE:
    // knight[e4] will give you a bitboard of all possible knight moves from e4 and so on
public:
    constant_moves_generator();
    // outputs the generated tables to tables.h
    void output_to_file();

private:
    std::array<uint64_t, 64> white_pawn = {};
    std::array<uint64_t, 64> black_pawn = {};
    std::array<uint64_t, 64> knight = {};
    std::array<uint64_t, 64> rook = {};
    std::array<uint64_t, 64> bishop = {};
    std::array<uint64_t, 64> queen = {};
    std::array<uint64_t, 64> king = {};

    void print_array_to_file(FILE* f, char* name, const std::array<uint64_t, 64> &arr);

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
