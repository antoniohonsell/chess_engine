#include <iostream>
#include <string>
#include <cstdlib>
#include "chess_board.h"
#include "constants_generator.h"
#include "input_parses.h"
#include "printing.h"
#include "tables.h"
#include <chrono>

int main(int argc, char **argv) {
    auto start = std::chrono::system_clock::now();
    std::cout << "Timer started" << std::endl;

    if (argc != 5
        || std::string(argv[1]) != "-H"
        || std::string(argv[3]) != "-m") {
        std::cerr << "Nahhh bro Usage: -H <input_file> -m <output_file>\n";
        std::exit(2);
    }

    auto input = input_parses(argv[2]);
    auto board = chess_board(input.get_inputs(), input.get_promotions());
    board.print();

    // auto gen = constants_generator();
    // gen.output_to_file();

    board.generate_all_moves();

    // Run test suites
    board.test_knight_generation();
    board.test_king_generation();
    board.test_rook_generation();
    board.test_bishop_generation();
    board.test_queen_generation();
    board.test_white_pawn_promotion();
    board.test_black_pawn_promotion();

    auto end = std::chrono::system_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "Elapsed time: " << elapsed.count() << " seconds\n";

    return 0;
}

