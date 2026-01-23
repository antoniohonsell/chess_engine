#include <iostream>
#include <string>
#include <cstdlib>
#include "chess_board.h"
#include "constants_generator.h"
#include "input_parses.h"
#include "printing.h"
#include "tables.h"
#include <chrono>
#include <fstream>
#include <stdexcept>
#include "eval-fun/min_max.h"

int main(int argc, char **argv) {
    // auto start = std::chrono::system_clock::now();
    // std::cout << "Timer started" << std::endl;

    if (argc != 5
        || std::string(argv[1]) != "-H"
        || std::string(argv[3]) != "-m") {
        std::cerr << "Nahhh bro Usage: -H <input_file> -m <output_file>\n";
        std::exit(2);
    }

    auto input = input_parses(argv[2]);
    auto inputs = input.get_inputs();
    auto promos = input.get_promotions();
    auto board = chess_board(inputs, promos);

    // board.print();

    // auto gen = constants_generator();
    // gen.output_to_file();

    // board.generate_all_moves();

    /*
    // Run test suites
    board.test_knight_generation();
    board.test_king_generation();
    board.test_rook_generation();
    board.test_bishop_generation();
    board.test_queen_generation();
    board.test_white_pawn_promotion();
    board.test_black_pawn_promotion();
    board.test_ep_left_king_in_check();
    board.test_complex_position();
    */



    //const bool whiteToMove = (inputs.size() % 2 == 0);
    const bool whiteToMove = (inputs.size() % 4 == 0);

    try {
        constexpr int MAX_DEPTH = 20;
        constexpr int THINK_MS  = 9500; // safety margin under 10s
        move_t best = find_best_move_timed(board, whiteToMove, MAX_DEPTH, THINK_MS);

        std::ofstream out(argv[4], std::ios::out | std::ios::trunc);
        if (!out) {
            throw std::runtime_error(std::string("Cannot open output file: ") + argv[4]);
        }

        out << best.to_string() << "\n";
    } catch (const std::exception& e) {
        std::cerr << "Error computing best move: " << e.what() << "\n";
        return 1;
    }

    // auto end = std::chrono::system_clock::now();
    // std::chrono::duration<double> elapsed = end - start;
    // std::cout << "Elapsed time: " << elapsed.count() << " seconds\n";

    return 0;
}
