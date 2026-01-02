//
// Created by kryst on 01.12.2025.
//

#ifndef CHESS_ENGINE_CONSTANTS_GENERATOR_H
#define CHESS_ENGINE_CONSTANTS_GENERATOR_H

#include <array>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <string>
#include <memory>


// ONLY CALL ONE TIME!!!!!!!!!!
class constants_generator {
    // meant to be used as singleton
    // USAGE:
    // knight[e4] will give you a bitboard of all possible knight moves from e4 and so on
public:
    constants_generator();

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
    std::array<std::array<uint64_t, 64>, 64> ray_between = {};
public:
    static const int rook_bits[64];
    static const int bishop_bits[64];
private:
    std::array<uint64_t, 64> rook_magic = {};
    std::array<uint64_t, 64> bishop_magic = {};
    std::array<std::unique_ptr<uint64_t[]>, 64> rook_table;
    std::array<std::unique_ptr<uint64_t[]>, 64> bishop_table;

    // code for magic number generation from https://www.chessprogramming.org/Looking_for_Magics
    static uint64_t random_uint64();

    static uint64_t random_uint64_fewbits();

    static int count_1s(uint64_t b);

    static int pop_1st_bit(uint64_t *bb);

    static uint64_t index_to_uint64(int index, int bits, uint64_t m);
public:
    static uint64_t rmask(int sq);

    static uint64_t bmask(int sq);
private:
    static uint64_t ratt(int sq, uint64_t block);

    static uint64_t batt(int sq, uint64_t block);

    static int transform(uint64_t b, uint64_t magic, int bits);

    static uint64_t find_magic(int sq, int m, int bishop);

    inline static int transform_index(uint64_t b, uint64_t magic, int bits);

    void print_array_to_file(FILE* f, const char* name, const std::array<uint64_t, 64> &arr);
    void print_between_to_file(FILE* f, const char* name, const std::array<std::array<uint64_t, 64>, 64> &arr);


    void generate_white_p();

    void generate_black_p();

    void generate_pawn();

    void generate_knight();

    void generate_rook();

    void generate_bishop();

    void generate_queen();

    void generate_king();

    void generate_magic();

    void generate_between();

    void generate_rook_table(FILE* f);

    void generate_bishop_table(FILE* f);
};


#endif//CHESS_ENGINE_CONSTANTS_GENERATOR_H
