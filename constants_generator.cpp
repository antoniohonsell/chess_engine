//
// Created by kryst on 01.12.2025.
//

#include <ranges>
#include <cstdio>

#include "constants_generator.h"

#include <memory>
#include <cmath>

#include "enumSquare.h"
#include "printing.h"

using enum enumSquare;

// Magic-bitboard static data
const int constants_generator::rook_bits[64] = {
  12, 11, 11, 11, 11, 11, 11, 12,
  11, 10, 10, 10, 10, 10, 10, 11,
  11, 10, 10, 10, 10, 10, 10, 11,
  11, 10, 10, 10, 10, 10, 10, 11,
  11, 10, 10, 10, 10, 10, 10, 11,
  11, 10, 10, 10, 10, 10, 10, 11,
  11, 10, 10, 10, 10, 10, 10, 11,
  12, 11, 11, 11, 11, 11, 11, 12
};

const int constants_generator::bishop_bits[64] = {
  6, 5, 5, 5, 5, 5, 5, 6,
  5, 5, 5, 5, 5, 5, 5, 5,
  5, 5, 7, 7, 7, 7, 5, 5,
  5, 5, 7, 9, 9, 7, 5, 5,
  5, 5, 7, 9, 9, 7, 5, 5,
  5, 5, 7, 7, 7, 7, 5, 5,
  5, 5, 5, 5, 5, 5, 5, 5,
  6, 5, 5, 5, 5, 5, 5, 6
};

constants_generator::constants_generator() {
    generate_pawn();
    generate_knight();
    generate_rook();
    generate_bishop();
    generate_queen();
    generate_king();
    generate_magic();
    generate_between();
}

void constants_generator::output_to_file() {
    FILE* file = fopen("../tables.h", "w");
    if (file == nullptr) {
        fprintf(stderr,"Failed to open tables.h for writing.");
        return;
    }
    fprintf(file,"// This file is auto-generated. Do not edit.\n");
    fprintf(file, "#ifndef TABLES_H\n#define TABLES_H\n\n");
    fprintf(file, "#include <array>\n");
    fprintf(file, "#include <cstdint>\n\n");
    // ...existing code...
    print_array_to_file(file, "white_pawn", this->white_pawn);
    print_array_to_file(file, "black_pawn", this->black_pawn);
    print_array_to_file(file, "knight", this->knight);
    print_array_to_file(file, "rook", this->rook);
    print_array_to_file(file, "bishop", this->bishop);
    print_array_to_file(file, "queen", this->queen);
    print_array_to_file(file, "king", this->king);
    print_array_to_file(file, "rook_magic", this->rook_magic);
    print_array_to_file(file, "bishop_magic", this->bishop_magic);
    print_between_to_file(file, "ray_between", this->ray_between);

    generate_rook_table(file);
    generate_bishop_table(file);

    fprintf(file, "#endif\n\n");
    fclose(file);
}

void constants_generator::print_array_to_file(FILE* f, const char* name, const std::array<uint64_t, 64> &arr) {
    //TODO: dont know if static is the best mby ask the turkish wizzard
    fprintf(f, "static const std::array<uint64_t, 64> %s = {\n\t", name);
    for (int i = 0; i < static_cast<int>(arr.size()); i++) {
        if (i % 8 == 0 && i != 0) fprintf(f, "\n\t");
        fprintf(f, "0x%016llxULL", (unsigned long long)arr[i]);
        if (i+1 < static_cast<int>(arr.size())) fprintf(f, ",");
    }
    fprintf(f, "\n};\n\n");
}

void constants_generator::print_between_to_file(FILE* f, const char* name, const std::array<std::array<uint64_t, 64>, 64> &arr) {
    fprintf(f, "static const uint64_t %s[64][64] = {\n", name);
    for (int i = 0; i < 64; ++i) {
        fprintf(f, "\t{ ");
        for (int j = 0; j < 64; ++j) {
            fprintf(f, "0x%016llxULL", (unsigned long long)arr[i][j]);
            if (j < 63) fprintf(f, ", ");
        }
        fprintf(f, " }%s\n", i < 63 ? "," : "");
    }
    fprintf(f, "};\n\n");
}

static inline uint64_t set_bit(const int position) { return 1ULL << position; }

void constants_generator::generate_pawn() {
    generate_white_p();
    generate_black_p();
}

void constants_generator::generate_white_p() {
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

void constants_generator::generate_black_p() {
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

void constants_generator::generate_knight() {
    const int dr[8] = {3, 3, 1, -1, -3, -3, -1, 1};
    const int df[8] = {1, -1, 3, 3, 1, -1, -3, -3};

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

void constants_generator::generate_rook() {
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

void constants_generator::generate_bishop() {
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

void constants_generator::generate_queen() {
    for (int i = 0; i < 64; ++i) {
        uint64_t mask = 0ULL;
        mask |= this->rook[i];
        mask |= this->bishop[i];

        this->queen[i] = mask;
    }
}

void constants_generator::generate_king() {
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

void constants_generator::generate_between() {
    const int dirs[8] = {1, -1, 8, -8, 9, -9, 7, -7};
    auto file_of = [](int sq) { return sq & 7; };
    auto rank_of = [](int sq) { return sq >> 3; };

    for (int s = 0; s < 64; ++s) {
        for (int d : dirs) {
            int cur = s + d;
            while (cur >= 0 && cur < 64 &&
                   std::abs(file_of(cur) - file_of(cur - d)) <= 1 &&
                   std::abs(rank_of(cur) - rank_of(cur - d)) <= 1) {
                uint64_t mask = 0ULL;
                for (int walk = s + d; walk != cur; walk += d) mask |= 1ULL << walk;
                ray_between[s][cur] = mask;
                cur += d;
            }
        }
    }
}

void constants_generator::generate_magic() {
    for (int square = 0; square < 64; ++square) {
        this->rook_magic[square] = find_magic(square, rook_bits[square], 0);
        this->bishop_magic[square] = find_magic(square, bishop_bits[square], 1);
    }
}

// Magic-number helpers (moved from main)
uint64_t constants_generator::random_uint64() {
    uint64_t u1 = static_cast<uint64_t>(rand()) & 0xFFFF;
    uint64_t u2 = static_cast<uint64_t>(rand()) & 0xFFFF;
    uint64_t u3 = static_cast<uint64_t>(rand()) & 0xFFFF;
    uint64_t u4 = static_cast<uint64_t>(rand()) & 0xFFFF;
    return u1 | (u2 << 16) | (u3 << 32) | (u4 << 48);
}

uint64_t constants_generator::random_uint64_fewbits() {
    return random_uint64() & random_uint64() & random_uint64();
}

int constants_generator::count_1s(uint64_t b) {
    int r;
    for (r = 0; b; r++, b &= b - 1) {};
    return r;
}

int constants_generator::pop_1st_bit(uint64_t *bb) {
    uint64_t b = *bb ^ (*bb - 1);
    unsigned int fold = static_cast<unsigned>((b & 0xffffffff) ^ (b >> 32));
    *bb &= (*bb - 1);
    static const int BitTable[64] = {
      63, 30, 3, 32, 25, 41, 22, 33, 15, 50, 42, 13, 11, 53, 19, 34, 61, 29, 2,
      51, 21, 43, 45, 10, 18, 47, 1, 54, 9, 57, 0, 35, 62, 31, 40, 4, 49, 5, 52,
      26, 60, 6, 23, 44, 46, 27, 56, 16, 7, 39, 48, 24, 59, 14, 12, 55, 38, 28,
      58, 20, 37, 17, 36, 8
    };
    return BitTable[(fold * 0x783a9b23) >> 26];
}

uint64_t constants_generator::index_to_uint64(int index, int bits, uint64_t m) {
    uint64_t result = 0ULL;
    for (int i = 0; i < bits; i++) {
        int j = pop_1st_bit(&m);
        if (index & (1 << i)) result |= (1ULL << j);
    }
    return result;
}

uint64_t constants_generator::rmask(int sq) {
    uint64_t result = 0ULL;
    int rk = sq / 8, fl = sq % 8;
    for (int r = rk + 1; r <= 6; r++) result |= (1ULL << (fl + r * 8));
    for (int r = rk - 1; r >= 1; r--) result |= (1ULL << (fl + r * 8));
    for (int f = fl + 1; f <= 6; f++) result |= (1ULL << (f + rk * 8));
    for (int f = fl - 1; f >= 1; f--) result |= (1ULL << (f + rk * 8));
    return result;
}

uint64_t constants_generator::bmask(int sq) {
    uint64_t result = 0ULL;
    int rk = sq / 8, fl = sq % 8;
    for (int r = rk + 1, f = fl + 1; r <= 6 && f <= 6; r++, f++) result |= (1ULL << (f + r * 8));
    for (int r = rk + 1, f = fl - 1; r <= 6 && f >= 1; r++, f--) result |= (1ULL << (f + r * 8));
    for (int r = rk - 1, f = fl + 1; r >= 1 && f <= 6; r--, f++) result |= (1ULL << (f + r * 8));
    for (int r = rk - 1, f = fl - 1; r >= 1 && f >= 1; r--, f--) result |= (1ULL << (f + r * 8));
    return result;
}

uint64_t constants_generator::ratt(int sq, uint64_t block) {
    uint64_t result = 0ULL;
    int rk = sq / 8, fl = sq % 8;
    for (int r = rk + 1; r <= 7; r++) {
        result |= (1ULL << (fl + r * 8));
        if (block & (1ULL << (fl + r * 8))) break;
    }
    for (int r = rk - 1; r >= 0; r--) {
        result |= (1ULL << (fl + r * 8));
        if (block & (1ULL << (fl + r * 8))) break;
    }
    for (int f = fl + 1; f <= 7; f++) {
        result |= (1ULL << (f + rk * 8));
        if (block & (1ULL << (f + rk * 8))) break;
    }
    for (int f = fl - 1; f >= 0; f--) {
        result |= (1ULL << (f + rk * 8));
        if (block & (1ULL << (f + rk * 8))) break;
    }
    return result;
}

uint64_t constants_generator::batt(int sq, uint64_t block) {
    uint64_t result = 0ULL;
    int rk = sq / 8, fl = sq % 8;
    for (int r = rk + 1, f = fl + 1; r <= 7 && f <= 7; r++, f++) {
        result |= (1ULL << (f + r * 8));
        if (block & (1ULL << (f + r * 8))) break;
    }
    for (int r = rk + 1, f = fl - 1; r <= 7 && f >= 0; r++, f--) {
        result |= (1ULL << (f + r * 8));
        if (block & (1ULL << (f + r * 8))) break;
    }
    for (int r = rk - 1, f = fl + 1; r >= 0 && f <= 7; r--, f++) {
        result |= (1ULL << (f + r * 8));
        if (block & (1ULL << (f + r * 8))) break;
    }
    for (int r = rk - 1, f = fl - 1; r >= 0 && f >= 0; r--, f--) {
        result |= (1ULL << (f + r * 8));
        if (block & (1ULL << (f + r * 8))) break;
    }
    return result;
}

int constants_generator::transform(uint64_t b, uint64_t magic, int bits) {
#if defined(USE_32_BIT_MULTIPLICATIONS)
    return static_cast<unsigned>((int)b * (int)magic ^ (int)(b >> 32) * (int)(magic >> 32)) >> (32 - bits);
#else
    return static_cast<int>((b * magic) >> (64 - bits));
#endif
}

uint64_t constants_generator::find_magic(int sq, int m, int bishop) {
    uint64_t mask, b[4096], a[4096], used[4096], magic;
    int n;

    mask = bishop ? bmask(sq) : rmask(sq);
    n = count_1s(mask);

    for (int i = 0; i < (1 << n); i++) {
        b[i] = index_to_uint64(i, n, mask);
        a[i] = bishop ? batt(sq, b[i]) : ratt(sq, b[i]);
    }

    for (int k = 0; k < 100000000; k++) {
        magic = random_uint64_fewbits();
        if (count_1s((mask * magic) & 0xFF00000000000000ULL) < 6) continue;
        for (int i = 0; i < 4096; i++) used[i] = 0ULL;
        int fail = 0;
        for (int i = 0; !fail && i < (1 << n); i++) {
            int j = transform(b[i], magic, m);
            if (used[j] == 0ULL) used[j] = a[i];
            else if (used[j] != a[i]) fail = 1;
        }
        if (!fail) return magic;
    }
    printf("***Failed***\n");
    return 0ULL;
}

inline int constants_generator::transform_index(uint64_t b, uint64_t magic, int bits) {
    return static_cast<int>((b*magic) >> (64 - bits));
}

void constants_generator::generate_rook_table(FILE* f) {
    fprintf(f, "static const uint64_t rook_table[64][4096] = {\n");

    for (int sq = 0; sq < 64; ++sq) {
        uint64_t mask = rmask(sq);
        int bits = rook_bits[sq];
        int occupancy_variations = 1 << bits;

        // Fill buffer
        std::unique_ptr<uint64_t[]> buffer(new uint64_t[4096]());
        for (int i = 0; i < occupancy_variations; ++i) {
            uint64_t blockers = index_to_uint64(i, count_1s(mask), mask);
            uint64_t attacks = ratt(sq, blockers);
            int magic_index = transform_index(blockers, this->rook_magic[sq], bits);
            buffer[magic_index] = attacks;
        }

        // Print buffer
        fprintf(f, "\t{\n\t\t");
        for (int i = 0; i < 4096; ++i) {
            fprintf(f, "0x%016llxULL", (unsigned long long)buffer[i]);

            if (i < 4095) fprintf(f, ", ");
            if ((i + 1) % 8 == 0) fprintf(f, "\n\t\t");
        }
        fprintf(f, "\n\t}%s\n", sq < 63 ? "," : "");

        // Store in class member for runtime access
        this->rook_table[sq] = std::move(buffer);
    }

    fprintf(f, "};\n\n");
}

void constants_generator::generate_bishop_table(FILE* f) {
    fprintf(f, "static const uint64_t bishop_table[64][512] = {\n");

    for (int sq = 0; sq < 64; ++sq) {
        uint64_t mask = bmask(sq);
        int bits = bishop_bits[sq];
        int occupancy_variations = 1 << bits;

        // Fill buffer
        std::unique_ptr<uint64_t[]> buffer(new uint64_t[512]());
        for (int i = 0; i < occupancy_variations; ++i) {
            uint64_t blockers = index_to_uint64(i, count_1s(mask), mask);
            uint64_t attacks = batt(sq, blockers);
            int magic_index = transform_index(blockers, this->bishop_magic[sq], bits);
            buffer[magic_index] = attacks;
        }

        // Print buffer
        fprintf(f, "\t{\n\t\t");
        for (int i = 0; i < 512; ++i) {
            fprintf(f, "0x%016llxULL", (unsigned long long)buffer[i]);

            if (i < 511) fprintf(f, ", ");
            if ((i + 1) % 8 == 0) fprintf(f, "\n\t\t");
        }
        fprintf(f, "\n\t}%s\n", sq < 63 ? "," : "");

        // Store in class member for runtime access
        this->bishop_table[sq] = std::move(buffer);
    }

    fprintf(f, "};\n\n");
}
