#include <iostream>
#include "chess_board.h"
#include "input_parses.h"
#include "printing.h"

int main(int argc, char **argv) {
    if (argc != 5
        || std::string(argv[1]) != "-H"
        || std::string(argv[3]) != "-m") {
        std::cerr << "Nahhh bro Usage: -H <input_file> -m <output_file>\n";
        std::exit(2);
    }

    auto input = input_parses(argv[2]);
    auto board = chess_board(input.get_inputs(), input.get_promotions());
    board.print();


    return 0;
}
