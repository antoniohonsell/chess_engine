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
    auto board = chess_board(input.get_inputs());
    board.print();

    constants_generator gen;
    // gen.output_to_file(); // regenerate tables.h if needed

    // Test knight moves
    std::cout << "\n=== Testing Knight Moves ===\n";
    auto one_knight = board.white_knights & -board.white_knights;
    auto knight_moves = board.generate_knight_moves(one_knight, board.white_pieces);

    std::cout << "white_knights (bitboard):" << '\n';
    printing::print_board(board.white_knights);
    std::cout << "occupancy (white_pieces):" << '\n';
    printing::print_board(board.white_pieces);
    std::cout << "Knight moves generated: " << knight_moves.size() << '\n';

    // Print each knight move destination
    if (!knight_moves.empty()) {
        std::cout << "Knight move destinations:" << '\n';
        for (const auto& move : knight_moves) {
            std::cout << "From square " << static_cast<int>(move.from)
                      << " to square " << static_cast<int>(move.to) << ":" << '\n';
            printing::print_board(1ULL << static_cast<int>(move.to));
        }
    }

    // Test king moves
    std::cout << "\n=== Testing King Moves ===\n";
    auto one_king = board.white_king & -board.white_king;
    auto king_moves = board.generate_king_moves(one_king, board.white_pieces);

    std::cout << "white_king (bitboard):" << '\n';
    printing::print_board(board.white_king);
    std::cout << "occupancy (white_pieces):" << '\n';
    printing::print_board(board.white_pieces);
    std::cout << "King moves generated: " << king_moves.size() << '\n';

    // Print each king move destination
    if (!king_moves.empty()) {
        std::cout << "King move destinations:" << '\n';
        for (const auto& move : king_moves) {
            std::cout << "From square " << static_cast<int>(move.from)
                      << " to square " << static_cast<int>(move.to) << ":" << '\n';
            printing::print_board(1ULL << static_cast<int>(move.to));
        }
    }

    auto end = std::chrono::system_clock::now();
    std::chrono::duration<double> elapsed = end - start;
    std::cout << "Elapsed time: " << elapsed.count() << " seconds\n";

    return 0;
}

//
//     auto input = input_parses(argv[2]);
//     auto board = chess_board(input.get_inputs());
//     board.print();
//
//     auto gen = constants_generator();
//     // gen.output_to_file();
//
//     // std::vector<move_t> knight_moves = board.generate_knight_moves(board.white_knights, board.white_pieces);
//     auto one_knight = board.white_knights & -board.white_knights;
//     auto single_knight_moves = board.generate_knight_moves(one_knight, board.white_pieces);
//
//     std::cout << "white_knights (bitboard):" << '\n';
//     printing::print_board(board.white_knights);
//     std::cout << "occupancy (white_pieces):" << '\n';
//     printing::print_board(board.white_pieces);
//     std::cout << "total knight moves generated: " << single_knight_moves.size() << '\n';
//     std::cout << "moves for selected knight (lsb): " << single_knight_moves.size() << '\n';
//     // std::cout << single_knight_moves[0].t << '\n';
//
//     return 0;
// }
