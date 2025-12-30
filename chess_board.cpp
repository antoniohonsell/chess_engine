//
// Created by alex on 30.11.25.
//

#include "chess_board.h"

#include <string>

#include "printing.h"
#include <utility>
#include "enumSquare.h"
#include "tables.h"
#include <stdexcept>

#include "constants_generator.h"

chess_board::chess_board(std::pmr::vector<uint64_t> board, std::pmr::vector<char> promos) {
    using enum enumSquare;
    white_pawns |= 1ULL << std::to_underlying(a2);
    white_pawns |= 1ULL << std::to_underlying(b2);
    white_pawns |= 1ULL << std::to_underlying(c2);
    white_pawns |= 1ULL << std::to_underlying(d2);
    white_pawns |= 1ULL << std::to_underlying(e2);
    white_pawns |= 1ULL << std::to_underlying(f2);
    white_pawns |= 1ULL << std::to_underlying(g2);
    white_pawns |= 1ULL << std::to_underlying(h2);

    black_pawns |= 1ULL << std::to_underlying(a7);
    black_pawns |= 1ULL << std::to_underlying(b7);
    black_pawns |= 1ULL << std::to_underlying(c7);
    black_pawns |= 1ULL << std::to_underlying(d7);
    black_pawns |= 1ULL << std::to_underlying(e7);
    black_pawns |= 1ULL << std::to_underlying(f7);
    black_pawns |= 1ULL << std::to_underlying(g7);
    black_pawns |= 1ULL << std::to_underlying(h7);

    white_rooks |= 1ULL << std::to_underlying(a1);
    white_rooks |= 1ULL << std::to_underlying(h1);

    black_rooks |= 1ULL << std::to_underlying(a8);
    black_rooks |= 1ULL << std::to_underlying(h8);

    white_knights |= 1ULL << std::to_underlying(b1);
    white_knights |= 1ULL << std::to_underlying(g1);

    black_knights |= 1ULL << std::to_underlying(b8);
    black_knights |= 1ULL << std::to_underlying(g8);

    white_bishops |= 1ULL << std::to_underlying(c1);
    white_bishops |= 1ULL << std::to_underlying(f1);

    black_bishops |= 1ULL << std::to_underlying(c8);
    black_bishops |= 1ULL << std::to_underlying(f8);

    white_queens |= 1ULL << std::to_underlying(d1);
    black_queens |= 1ULL << std::to_underlying(d8);

    white_king |= 1ULL << std::to_underlying(e1);
    black_king |= 1ULL << std::to_underlying(e8);

    for(size_t i = 0; i < board.size(); i = i + 2) {
        make_a_move(board[i], board[i + 1], promos[i + 1]);
    }
    this->update_occupancies();
}

void chess_board::serialize_bitboard(uint64_t attacks, int from, std::vector<move_t> &serialized_moves) {
    while(attacks) {
        // Get the position of the least significant bit (LSB) (the first one from the right)
        const int to = __builtin_ctzll(attacks);
        move_t move = {static_cast<enumSquare>(from), static_cast<enumSquare>(to)};
        serialized_moves.push_back(move);

        attacks &= attacks - 1; // Clear the LSB
    }
}

std::vector<move_t> chess_board::generate_knight_moves(uint64_t knight_positions, uint64_t pieces_of_color) {
    uint64_t knights = knight_positions;
    std::vector<move_t> serialized_moves = {};

    while(knights) {
        // Get the position of the least significant bit (LSB) (the first one from the right)
        const int pos = __builtin_ctzll(knights);

        uint64_t attack_from_pos = knight[pos];
        // Mask out own pieces
        uint64_t attacks = attack_from_pos & ~pieces_of_color;

        // now we serialize the attacks i.e., we convert them to numbers from the scary bitboard
        serialize_bitboard(attacks, pos, serialized_moves);

        knights &= knights - 1; // Clear the LSB
    }
    return serialized_moves;
}

std::vector<move_t> chess_board::generate_king_moves(uint64_t king_position, uint64_t pieces_of_color) {
    uint64_t kings = king_position;
    std::vector<move_t> serialized_moves = {};

    while(kings) {
        const int pos = __builtin_ctzll(kings);
        uint64_t attack_from_pos = king[pos];
        uint64_t attacks = attack_from_pos & ~pieces_of_color;
        serialize_bitboard(attacks, pos, serialized_moves);
        kings &= kings - 1;
    }
    return serialized_moves;
}

std::vector<move_t> chess_board::generate_rook_moves(uint64_t rook_positions, uint64_t all_pieces,
                                                    uint64_t pieces_of_color) {
    uint64_t rooks = rook_positions;
    std::vector<move_t> serialized_moves = {};

    while(rooks) {
        int pos = __builtin_ctzll(rooks);
        // Magic operation
        uint64_t occ = all_pieces & constants_generator::rmask(pos);
        uint64_t hash = occ * rook_magic[pos];
        int shift = 64 - constants_generator::rook_bits[pos];
        uint64_t index = hash >> shift;
        uint64_t attack_from_pos = rook_table[pos][index];
        // Mask out own pieces
        uint64_t final_attacks = attack_from_pos & ~pieces_of_color;
        serialize_bitboard(final_attacks, pos, serialized_moves);
        rooks &= rooks - 1;
    }
    return serialized_moves;
}

std::vector<move_t> chess_board::generate_bishop_moves(uint64_t bishop_positions, uint64_t all_pieces,
                                                        uint64_t pieces_of_color) {
    uint64_t bishops = bishop_positions;
    std::vector<move_t> serialized_moves = {};

    while(bishops) {
        int pos = __builtin_ctzll(bishops);
        uint64_t occ = all_pieces & constants_generator::bmask(pos);
        uint64_t hash = occ * bishop_magic[pos];
        int shift = 64 - constants_generator::bishop_bits[pos];
        uint64_t index = hash >> shift;
        uint64_t attack_from_pos = bishop_table[pos][index];
        uint64_t final_attacks = attack_from_pos & ~pieces_of_color;
        serialize_bitboard(final_attacks, pos, serialized_moves);
        bishops &= bishops - 1;
    }
    return serialized_moves;
}

std::vector<move_t> chess_board::generate_queen_moves(uint64_t queen_position, uint64_t all_pieces,
                                                        uint64_t pieces_of_color) {
    uint64_t queen = queen_position;
    std::vector<move_t> serialized_moves = {};

    //TODO: maybe make it faster, we are effectively copying the array now
    auto move_like_rook = generate_rook_moves(queen, all_pieces, pieces_of_color);
    serialized_moves.insert(std::end(serialized_moves), std::begin(move_like_rook),
                        std::end(move_like_rook));
    auto move_like_bishop = generate_bishop_moves(queen, all_pieces, pieces_of_color);
    serialized_moves.insert(std::end(serialized_moves), std::begin(move_like_bishop),
                        std::end(move_like_bishop));

    return serialized_moves;
}

std::vector<move_t> chess_board::generate_pawn_moves(uint64_t pawn_positions, uint64_t all_pieces,
                                                    uint64_t pieces_of_color, bool is_white) {
    std::vector<move_t> serialized_moves = {};
    // Single push
    if(is_white) {
        uint64_t single_push = (pawn_positions << 8) & ~all_pieces;
        // Remove the pawns that are on the 8th rank
        single_push &= 0x00FFFFFFFFFFFFFFULL;
        while(single_push) {
            int to = __builtin_ctzll(single_push);
            move_t move = {static_cast<enumSquare>(to - 8), static_cast<enumSquare>(to)};
            serialized_moves.push_back(move);
            single_push &= single_push - 1;
        }
    }
    else {
        uint64_t single_push = (pawn_positions >> 8) & ~all_pieces;
        // Remove the pawns that are on the 1st rank
        single_push &= 0xFFFFFFFFFFFFFF00ULL;
        while(single_push) {
            int to = __builtin_ctzll(single_push);
            move_t move = {static_cast<enumSquare>(to + 8), static_cast<enumSquare>(to)};
            serialized_moves.push_back(move);
            single_push &= single_push - 1;
        }
    }

    // Double push
    if(is_white) {
        uint64_t double_push = (pawn_positions << 16) & ~all_pieces & 0x00000000FF000000ULL;
        while(double_push) {
            int to = __builtin_ctzll(double_push);
            move_t move = {static_cast<enumSquare>(to - 16), static_cast<enumSquare>(to)};
            serialized_moves.push_back(move);
            double_push &= double_push - 1;
        }
    }
    else {
        uint64_t double_push = (pawn_positions >> 16) & ~all_pieces & 0x000000FF00000000ULL;
        while(double_push) {
            int to = __builtin_ctzll(double_push);
            move_t move = {static_cast<enumSquare>(to + 16), static_cast<enumSquare>(to)};
            serialized_moves.push_back(move);
            double_push &= double_push - 1;
        }
    }
    // Prevents h-file pawn to wrap around to a-file
    uint64_t not_a_file = 0xFEFEFEFEFEFEFEFEULL;
    // Prevents a-file pawn to wrap around to h-file
    uint64_t not_h_file = 0x7F7F7F7F7F7F7F7FULL;
    // Captures
    if(is_white) {
        uint64_t right_captures = (pawn_positions << 9) & ~pieces_of_color & not_a_file;
        uint64_t left_captures = (pawn_positions << 7) & ~pieces_of_color & not_h_file;
        while(right_captures) {
            int to = __builtin_ctzll(right_captures);
            move_t move = {static_cast<enumSquare>(to - 9), static_cast<enumSquare>(to)};
            serialized_moves.push_back(move);
            right_captures &= right_captures - 1;
        }
        while(left_captures) {
            int to = __builtin_ctzll(left_captures);
            move_t move = {static_cast<enumSquare>(to - 7), static_cast<enumSquare>(to)};
            serialized_moves.push_back(move);
            left_captures &= left_captures - 1;
        }
    }
    else {
        uint64_t right_captures = (pawn_positions >> 7) & ~pieces_of_color & not_a_file;
        uint64_t left_captures = (pawn_positions >> 9) & ~pieces_of_color & not_h_file;
        while(right_captures) {
            int to = __builtin_ctzll(right_captures);
            move_t move = {static_cast<enumSquare>(to + 7), static_cast<enumSquare>(to)};
            serialized_moves.push_back(move);
            right_captures &= right_captures - 1;
        }
        while(left_captures) {
            int to = __builtin_ctzll(left_captures);
            move_t move = {static_cast<enumSquare>(to + 9), static_cast<enumSquare>(to)};
            serialized_moves.push_back(move);
            left_captures &= left_captures - 1;
        }
    }
    // Promotions
    if(is_white) {
        uint64_t promotion_push = (pawn_positions << 8) & ~all_pieces & 0xFF00000000000000ULL;
        while(promotion_push) {
            int to = __builtin_ctzll(promotion_push);
            for(char promo: {QUEEN_PROMOTION, ROOK_PROMOTION, BISHOP_PROMOTION, KNIGHT_PROMOTION}) {
                move_t move = {static_cast<enumSquare>(to - 8), static_cast<enumSquare>(to), promo};
                serialized_moves.push_back(move);
            }
            promotion_push &= promotion_push - 1;
        }
    }
    else {
        uint64_t promotion_push = (pawn_positions >> 8) & ~all_pieces & 0x00000000000000FFULL;
        while(promotion_push) {
            int to = __builtin_ctzll(promotion_push);
            for(char promo: {QUEEN_PROMOTION, ROOK_PROMOTION, BISHOP_PROMOTION, KNIGHT_PROMOTION}) {
                move_t move = {static_cast<enumSquare>(to + 8), static_cast<enumSquare>(to), promo};
                serialized_moves.push_back(move);
            }
            promotion_push &= promotion_push - 1;
        }
    }

    return serialized_moves;
}


void chess_board::update_occupancies() {
    white_pieces |= white_pawns;
    white_pieces |= white_knights;
    white_pieces |= white_rooks;
    white_pieces |= white_bishops;
    white_pieces |= white_queens;
    white_pieces |= white_king;

    black_pieces |= black_pawns;
    black_pieces |= black_knights;
    black_pieces |= black_rooks;
    black_pieces |= black_bishops;
    black_pieces |= black_queens;
    black_pieces |= black_king;

    general_occupancy |= white_pieces;
    general_occupancy |= black_pieces;
}


void chess_board::print() const {
    printing::print_board(this->general_occupancy);
}

void chess_board::make_a_move(uint64_t from, uint64_t to, char promotion) {
    if(promotion == '\0') {
        move_piece_simple(from, to);
        return;
    }

    if(!promote_pawn(from, to, promotion)) {
        throw std::invalid_argument("invalid promotion");
    }
}

void chess_board::move_piece_simple(uint64_t from, uint64_t to) const {
    for(uint64_t *piece_move: piece_moves) {
        *piece_move &= ~to;
    }

    for(uint64_t *piece_move: piece_moves) {
        if(*piece_move & from) {
            *piece_move &= ~from;
            *piece_move |= to;
            break;
        }
    }
}

bool chess_board::promote_pawn(uint64_t from, uint64_t to, char promotion) {
    bool white_pawn = (white_pawns & from) != 0;
    bool black_pawn = (black_pawns & from) != 0;

    if(!white_pawn && !black_pawn) {
        return false;
    }

    for(uint64_t *piece_move: piece_moves) {
        *piece_move &= ~to;
    }

    if(white_pawn) {
        white_pawns &= ~from;
        switch(promotion) {
            case 'q': white_queens |= to;
                break;
            case 'r': white_rooks |= to;
                break;
            case 'b': white_bishops |= to;
                break;
            case 'n': white_knights |= to;
                break;
            default: return false;
        }
    } else {
        black_pawns &= ~from;
        switch(promotion) {
            case 'q': black_queens |= to;
                break;
            case 'r': black_rooks |= to;
                break;
            case 'b': black_bishops |= to;
                break;
            case 'n': black_knights |= to;
                break;
            default: return false;
        }
    }

    return true;
}


void chess_board::print_queens() const {
    printing::print_board(white_queens);
    printing::print_board(black_queens);
}
