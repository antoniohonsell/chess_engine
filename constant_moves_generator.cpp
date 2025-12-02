//
// Created by kryst on 01.12.2025.
//

#include <ranges>

#include "constant_moves_generator.h"
#include "enumSquare.h"
#include "printing.h"

using enum enumSquare;

constant_moves_generator::constant_moves_generator() {
    generate_pawn();
    generate_knight();
    generate_rook();
    generate_bishop();
    generate_queen();
    generate_king();
}


static inline uint64_t set_bit(const int position){ return 1ULL << position; }

void constant_moves_generator::generate_pawn() {
    generate_white_p();
    generate_black_p();
}

//TODO: maybe change to iterate over the enumSquare, not just over 0-63


void constant_moves_generator::generate_white_p() {
    for (int i = 0; i < 64; i++) {
        uint64_t mask = set_bit(i);
        // Check if the position one rank(row) above is not out of the chess board
        if (i + 8 < 64) {
            mask |= set_bit(i + 8);
        }
        // Add additional move if on starting position
        if (i/8 == 1) {
            mask |= set_bit(i + 8 * 2);
        }

        this->white_pawn[i] = mask;
    }
}

void constant_moves_generator::generate_black_p() {
    for (int i = 0; i < 64; i++) {
        uint64_t mask = set_bit(i);
        // Check if the position one rank(row) down is not out of the chess board
        if (i - 8 >= 0) {
            mask |= set_bit(i - 8);
        }
        // Add additional move if on starting position
        if (i/8 == 6) {
            mask |= set_bit(i - 8 * 2);
        }

        this->black_pawn[i] = mask;
    }
}

void constant_moves_generator::generate_knight() {
    // All possible move combination for a knight to move
    // dr = change in row(rank), df = change in file(column)
    // e.g. from c4 to d6 -> dr=2, df=1
    const int dr[8] = {  2,  2,  1, -1, -2, -2, -1,  1 };
    const int df[8] = {  1, -1,  2,  2,  1, -1, -2, -2 };

    for (int i = 0; i < 64; ++i) {
        uint64_t mask = set_bit(i);
        int rank = i / 8; // 0...7 (row)
        int file = i % 8; // 0...7 a...h (column)

        for (int j = 0; j < 8; ++j) {
            int new_rank = rank + dr[j];
            int new_file = file + df[j];
            if (new_rank >= 0 && new_rank < 8 && new_file >= 0 && new_file < 8) {
                mask |= set_bit(new_file + 8*new_rank);
            }
        }

        this->knight[i] = mask;
    }
}

void constant_moves_generator::generate_rook() {
    for(int i = 0; i < 64; ++i){
        // We start with a bit board that has the current field marked as 1
        uint64_t mask = (set_bit(i));
        int rank = i / 8; // 0...7 (row)
        int file = i % 8; // 0...7 a...h (column)

        // UP
        for (int j = rank + 1; j < 8; ++j) {
            mask |= set_bit(file + 8*j);
        }
        // DOWN
        for (int j = rank - 1; j >= 0; --j) {
            mask |= set_bit(file + 8*j);
        }
        // LEFT
        for (int j = file - 1; j >= 0; --j) {
            mask |= set_bit(j + 8*rank);
        }
        // RIGHT
        for (int j = file + 1; j < 8; ++j) {
                mask |= set_bit(j + 8*rank);
        }

        this->rook[i] = mask;
    }
}

void constant_moves_generator::generate_bishop() {
    for(int i = 0; i < 64; ++i) { // i=1
        uint64_t mask = set_bit(i);
        int rank = i / 8;
        int file = i % 8;
        // TOP-RIGHT
        //TODO:delete helper int variables
        for (int j = 1; j < 8; ++j) {
            int new_rank = rank + j;
            int new_file = file + j;
            if (new_rank >= 8 || new_file >= 8) break;
            mask |= set_bit(new_file + 8*new_rank);
        }
        // TOP-LEFT
        for (int j = 1; j < 8; ++j) {
            int new_rank = rank + j;
            int new_file = file - j;
            if (new_rank >= 8 || new_file < 0) break;
            mask |= set_bit(new_file + 8*new_rank);
        }
        // DOWN-RIGHT
        for (int j = 1; j < 8; ++j) {
            int new_rank = rank - j;
            int new_file = file + j;
            // if (new_rank >= 0 && new_file < 8) {
            //     mask |= set_bit(new_file + 8*new_rank);
            // }
            if (new_rank < 0 || new_file >= 8) break;
            mask |= set_bit(new_file + 8*new_rank);
        }
        // DOWN-LEFT
        for (int j = 1; j < 8; ++j) {
            int new_rank = rank - j;
            int new_file = file - j;
            if (new_rank < 0 || new_file < 0) break;
            mask |= set_bit(new_file + 8*new_rank);
        }

        this->bishop[i] = mask;
    }
}

void constant_moves_generator::generate_queen() {
    // Queen is just a combination of rook and bishop
    for (int i = 0; i < 64; ++i) {
        uint64_t mask = 0ULL;
        mask |= this->rook[i];
        mask |= this->bishop[i];

        this->queen[i] = mask;
    }
}

void constant_moves_generator::generate_king() {
    // All possible move combination for a king to move
    // dr = change in row(rank), df = change in file(column)
    // e.g. from c4 to d5 -> dr=1, df=1
    const int dr[8] = {  1,  1,  0, -1, -1, -1,  0,  1 };
    const int df[8] = {  0,  1,  1,  1,  0, -1, -1, -1 };

    for (int i = 0; i < 64; ++i) {
        uint64_t mask = set_bit(i);
        int rank = i / 8; // 0...7 (row)
        int file = i % 8; // 0...7 a...h (column)

        for (int j = 0; j < 8; ++j) {
            int new_rank = rank + dr[j];
            int new_file = file + df[j];
            if (new_rank >= 0 && new_rank < 8 && new_file >= 0 && new_file < 8) {
                mask |= set_bit(new_file + 8*new_rank);
            }
        }

        this->king[i] = mask;
    }
}
