//
// Created by alex on 30.11.25.
//

#include "input_parses.h"

#include <cctype>
#include <cstdio>
#include <cstdlib>


input_parses::input_parses(const char * input_file) {
    this->input_file = input_file;
    this->parse_inputs();

}

void input_parses::parse_inputs() {
    FILE *input = fopen(this->input_file, "r");
    int rank;
    int file;

    if (input == nullptr) {
        exit(3);
    }

    while ((file = std::fgetc(input)) != EOF)
    {
        if (std::isspace(file)) {
            continue;
        }

        rank = std::fgetc(input);
        if (rank == EOF) {
            break;
        }

        auto rankChar = static_cast<char>(rank);
        auto fileChar = static_cast<char>(file);

        int fileIndex = fileChar - 'a';
        int rankIndex = rankChar - '1';

        int squareIndex = rankIndex * 8 + fileIndex;
        std::uint64_t bit_board = 1ULL << squareIndex;
        inputs.push_back(bit_board);
    }

    std::fclose(input);
}

std::pmr::vector<uint64_t> input_parses::get_inputs() const{
    return inputs;
}

