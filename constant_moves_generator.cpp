//
// Created by kryst on 01.12.2025.
//

#include <ranges>

#include <cstdio>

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

void constant_moves_generator::output_to_file() {
    FILE* file = fopen("../tables.h", "w");
    if (file == nullptr) {
        fprintf(stderr,"Failed to open tables.h for writing.");
        return;
    }
    fprintf(file, "#ifndef TABLES_H\n#define TABLES_H\n\n");
    fprintf(file, "#include <array>\n");
    fprintf(file, "#include <cstdint>\n\n");
    // char* names[] = {"white_pawn", "black_pawn", "knight", "rook", "bishop", "queen", "king"};
    // std::array<std::array<uint64_t, 64>, 64> arr = {this->white_pawn, };
    //TODO: make this into a for loop or just make it sustainable
    print_array_to_file(file, "white_pawn", this->white_pawn);
    print_array_to_file(file, "black_pawn", this->black_pawn);
    print_array_to_file(file, "knight", this->knight);
    print_array_to_file(file, "rook", this->rook);
    print_array_to_file(file, "bishop", this->bishop);
    print_array_to_file(file, "queen", this->queen);
    print_array_to_file(file, "king", this->king);

    fprintf(file, "#endif\n\n");
    fclose(file);
}

void constant_moves_generator::print_array_to_file(FILE* f, char* name, const std::array<uint64_t, 64> &arr) {
    //TODO: dont know if static is the best mby ask the turkish wizzard
    fprintf(f, "static const std::array<uint64_t, 64> %s = {\n\t", name);
    for (int i = 0; i < arr.size(); i++) {
        if (i % 8 == 0 && i != 0) fprintf(f, "\n\t");
        fprintf(f, "0x%016llxULL", (unsigned long long)arr[i]);
        if (i+1 < arr.size()) fprintf(f, ",");
    }
    fprintf(f, "\n};\n\n");
}


static inline uint64_t set_bit(const int position) { return 1ULL << position; }

void constant_moves_generator::generate_pawn() {
    generate_white_p();
    generate_black_p();
}

void constant_moves_generator::generate_white_p() {
    for (int i = 8; i < 56; i++) {
        uint64_t mask = set_bit(i);

        if (i + 8 < 64) {
            // out of the chess board
            mask |= set_bit(i + 8);
        }

        if (i / 8 == 1) {
            // starting position
            mask |= set_bit(i + 8 * 2);
        }

        this->white_pawn[i] = mask;
    }
}

void constant_moves_generator::generate_black_p() {
    for (int i = 8; i < 64; i++) {
        uint64_t mask = set_bit(i);
        if (i - 8 >= 0) {
            mask |= set_bit(i - 8);
        }
        if (i / 8 == 6) {
            mask |= set_bit(i - 8 * 2);
        }

        this->black_pawn[i] = mask;
    }
}

void constant_moves_generator::generate_knight() {
    const int dr[8] = {2, 2, 1, -1, -2, -2, -1, 1};
    const int df[8] = {1, -1, 2, 2, 1, -1, -2, -2};

    for (int i = 0; i < 64; ++i) {
        uint64_t mask = set_bit(i);
        int rank = i / 8;
        int file = i % 8;

        for (int j = 0; j < 8; ++j) {
            int new_rank = rank + dr[j];
            int new_file = file + df[j];
            if (new_rank >= 0 && new_rank < 8 && new_file >= 0 && new_file < 8) {
                mask |= set_bit(new_file + 8 * new_rank);
            }
        }

        this->knight[i] = mask;
    }
}

void constant_moves_generator::generate_rook() {
    for (int i = 0; i < 64; ++i) {
        uint64_t mask = (set_bit(i));
        int rank = i / 8;
        int file = i % 8;

        // UP
        for (int j = rank + 1; j < 8; ++j) {
            mask |= set_bit(file + 8 * j);
        }
        // DOWN
        for (int j = rank - 1; j >= 0; --j) {
            mask |= set_bit(file + 8 * j);
        }
        // LEFT
        for (int j = file - 1; j >= 0; --j) {
            mask |= set_bit(j + 8 * rank);
        }
        // RIGHT
        for (int j = file + 1; j < 8; ++j) {
            mask |= set_bit(j + 8 * rank);
        }

        this->rook[i] = mask;
    }
}

void constant_moves_generator::generate_bishop() {
    for (int i = 0; i < 64; ++i) {
        uint64_t mask = set_bit(i);
        int rank = i / 8;
        int file = i % 8;
        // TOP-RIGHT
        for (int j = 1; j < 8; ++j) {
            int new_rank = rank + j;
            int new_file = file + j;
            if (new_rank >= 8 || new_file >= 8) break;
            mask |= set_bit(new_file + 8 * new_rank);
        }
        // TOP-LEFT
        for (int j = 1; j < 8; ++j) {
            int new_rank = rank + j;
            int new_file = file - j;
            if (new_rank >= 8 || new_file < 0) break;
            mask |= set_bit(new_file + 8 * new_rank);
        }
        // DOWN-RIGHT
        for (int j = 1; j < 8; ++j) {
            int new_rank = rank - j;
            int new_file = file + j;
            if (new_rank < 0 || new_file >= 8) break;
            mask |= set_bit(new_file + 8 * new_rank);
        }
        // DOWN-LEFT
        for (int j = 1; j < 8; ++j) {
            int new_rank = rank - j;
            int new_file = file - j;
            if (new_rank < 0 || new_file < 0) break;
            mask |= set_bit(new_file + 8 * new_rank);
        }

        this->bishop[i] = mask;
    }
}

void constant_moves_generator::generate_queen() {
    for (int i = 0; i < 64; ++i) {
        uint64_t mask = 0ULL;
        mask |= this->rook[i];
        mask |= this->bishop[i];

        this->queen[i] = mask;
    }
}

void constant_moves_generator::generate_king() {
    const int dr[8] = {1, 1, 0, -1, -1, -1, 0, 1};
    const int df[8] = {0, 1, 1, 1, 0, -1, -1, -1};

    for (int i = 0; i < 64; ++i) {
        uint64_t mask = set_bit(i);
        int rank = i / 8;
        int file = i % 8;

        for (int j = 0; j < 8; ++j) {
            int new_rank = rank + dr[j];
            int new_file = file + df[j];
            if (new_rank >= 0 && new_rank < 8 && new_file >= 0 && new_file < 8) {
                mask |= set_bit(new_file + 8 * new_rank);
            }
        }

        this->king[i] = mask;
    }
}
