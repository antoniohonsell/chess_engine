//
// Created by alex on 30.11.25.
//

#include "printing.h"

#include <cstdio>


void printing::printing_board(std::uint64_t board) {
    std::printf("\n");
    for (int rank = 7; rank >= 0; --rank) {
        for (int file = 0; file < 8; ++file) {
            int squareIndex = rank * 8 + file;
            int bit = (board >> squareIndex) & 1ULL;
            std::printf("%d", bit);
        }
        std::printf("\n");
    }
    std::printf("\n");
}
