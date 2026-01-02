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
    if (input == nullptr) {
        exit(3);
    }

    int rank; // column
    int file; // row

    bool is_promotion = false;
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
        promotions.push_back('\0');

        if (is_promotion)
        {
            if (int c = std::fgetc(input); c != EOF && !std::isspace(static_cast<unsigned char>(c)))
            {
                auto promChar = static_cast<char>(c);
                if (promChar == 'q' || promChar == 'r' || promChar == 'b' || promChar == 'n') {
                    promotions.back() = promChar;
                }
                else
                {
                    std::ungetc(c, input);
                }
            }
            is_promotion = false;
        }
        else{
            is_promotion = true;
        }
    }

    std::fclose(input);
}

[[nodiscard]] std::pmr::vector<uint64_t> input_parses::get_inputs() const noexcept{
    return inputs;
}

[[nodiscard]] std::pmr::vector<char> input_parses::get_promotions() const noexcept
{
    return promotions;
}

