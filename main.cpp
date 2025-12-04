#include <iostream>
#include "chess_board.h"
#include "input_parses.h"
#include "constant_moves_generator.h"
#include "printing.h"
#include "enumSquare.h"

int main(int argc, char **argv) {
    if (argc != 5
        || std::string(argv[1]) != "-H"
        || std::string(argv[3]) != "-m") {
        std::cerr << "Nahhh bro Usage: -H <input_file> -m <output_file>\n";
        std::exit(2);
    }

    auto input = input_parses(argv[2]);
    auto board = chess_board(input.get_inputs());
    board.print();

    auto co_mov = constant_moves_generator();
    for (int i=0;i<64;i++){
            printing::printing_board(co_mov.white_pawn[i]);

    }

    return 0;
}
