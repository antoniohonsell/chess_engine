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
#include <iostream>
#include "constants_generator.h"
#include <algorithm>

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
        uint64_t from = board[i];
        uint64_t to = board[i + 1];
        int from_sq = __builtin_ctzll(from);
        int to_sq = __builtin_ctzll(to);
        bool pawn_move = (white_pawns & from) || (black_pawns & from);

        make_a_move(from, to, promos[i + 1]);
        handle_castling(from, to);

        ep_square = enumSquare::NUM_SQUARES;
        if (pawn_move && std::abs(from_sq - to_sq) == 16) {
            ep_square = static_cast<enumSquare>((from_sq + to_sq) / 2);
        }
    }
    this->update_occupancies();
}

void chess_board::serialize_bitboard(uint64_t attacks, int from, std::vector<move_t> &serialized_moves, bool is_white) {
    const uint64_t enemy_king = is_white ? black_king : white_king;

    // Filter illegal according to pin mask and prevent "capture king" moves
    attacks = attacks & (is_white ? white_pin_masks[from] : black_pin_masks[from]);
    uint64_t bb = attacks & ~enemy_king;

    while (bb) {
        const int to = __builtin_ctzll(bb);
        serialized_moves.push_back({static_cast<enumSquare>(from), static_cast<enumSquare>(to), '\0'});
        bb &= bb - 1;
    }
}

void chess_board::generate_knight_moves(uint64_t knight_positions, uint64_t pieces_of_color, bool is_white, std::vector<move_t>& serialized_moves) {
    uint64_t knights = knight_positions;
    bool in_check = is_white ? white_in_check : black_in_check;
    while(knights) {
        // Get the position of the least significant bit (LSB) (the first one from the right)
        const int pos = __builtin_ctzll(knights);

        uint64_t attack_from_pos = knight[pos];
        // Mask out own pieces
        uint64_t attacks = attack_from_pos & ~pieces_of_color;
        uint64_t legal_attacks = attacks & (is_white ? white_pin_masks[pos] : black_pin_masks[pos]);
        if (in_check) {
            legal_attacks &= (is_white ? white_check_mask : black_check_mask);
        }

        serialize_bitboard(legal_attacks, pos, serialized_moves, is_white);
        knights &= knights - 1; // Clear the LSB
    }
}

void chess_board::generate_king_moves(uint64_t king_position, uint64_t pieces_of_color, bool is_white, std::vector<move_t>& serialized_moves) {
    uint64_t kings = king_position;
    while(kings) {
        const int pos = __builtin_ctzll(kings);
        uint64_t attack_from_pos = king[pos];
        uint64_t attacks = attack_from_pos & ~pieces_of_color;
        uint64_t all_enemy_attacks = get_opponent_attack_bitboard(is_white);
        attacks &= ~all_enemy_attacks;
        serialize_bitboard(attacks, pos, serialized_moves, is_white);
        kings &= kings - 1;
    }
}

void chess_board::generate_rook_moves(uint64_t rook_positions, uint64_t all_pieces,
                                                    uint64_t pieces_of_color, bool is_white, std::vector<move_t>& serialized_moves) {
    uint64_t rooks = rook_positions;
    bool in_check = is_white ? white_in_check : black_in_check;
    while(rooks) {
        int pos = __builtin_ctzll(rooks);
        // Magic operation
        uint64_t attack_from_pos = get_slider_attack_bitboard(pos, all_pieces, false);
        // Mask out own pieces
        uint64_t final_attacks = attack_from_pos & ~pieces_of_color;
        uint64_t legal_attacks = final_attacks & (is_white ? white_pin_masks[pos] : black_pin_masks[pos]);
        if(in_check) {
            legal_attacks &= (is_white ? white_check_mask : black_check_mask);
        }

        serialize_bitboard(legal_attacks, pos, serialized_moves, is_white);
        rooks &= rooks - 1;
    }
}

void chess_board::generate_bishop_moves(uint64_t bishop_positions, uint64_t all_pieces,
                                                        uint64_t pieces_of_color, bool is_white, std::vector<move_t>& serialized_moves) {
    uint64_t bishops = bishop_positions;
    bool in_check = is_white ? white_in_check : black_in_check;
    while(bishops) {
        int pos = __builtin_ctzll(bishops);
        uint64_t attack_from_pos = get_slider_attack_bitboard(pos, all_pieces, true);
        uint64_t final_attacks = attack_from_pos & ~pieces_of_color;
        uint64_t legal_attacks = final_attacks & (is_white ? white_pin_masks[pos] : black_pin_masks[pos]);
        if(in_check) {
            legal_attacks &= (is_white ? white_check_mask : black_check_mask);
        }

        serialize_bitboard(legal_attacks, pos, serialized_moves, is_white);
        bishops &= bishops - 1;
    }
}

void chess_board::generate_queen_moves(uint64_t queen_position, uint64_t all_pieces,
                                                        uint64_t pieces_of_color, bool is_white, std::vector<move_t>& serialized_moves) {
    // Queen moves like rook + bishop
    generate_rook_moves(queen_position, all_pieces, pieces_of_color, is_white, serialized_moves);
    generate_bishop_moves(queen_position, all_pieces, pieces_of_color, is_white, serialized_moves);
}

void chess_board::generate_pawn_moves(uint64_t pawn_positions, uint64_t all_pieces,
                                                     uint64_t pieces_of_color, bool is_white, std::vector<move_t>& serialized_moves) {
    bool in_check = is_white ? white_in_check : black_in_check;
    // Single push
    if(is_white) {
        uint64_t single_push = (pawn_positions << 8) & ~all_pieces;
        // Remove the pawns that are on the 8th rank
        single_push &= 0x00FFFFFFFFFFFFFFULL;
        if (in_check) {
            single_push &= white_check_mask;
        }
        while(single_push) {
            int to = __builtin_ctzll(single_push);
            int from = to - 8;
            if ((1ULL << to) & white_pin_masks[from]) {
                move_t move = {static_cast<enumSquare>(from), static_cast<enumSquare>(to)};
                serialized_moves.push_back(move);
            }
            single_push &= single_push - 1;
        }
    }
    else {
        uint64_t single_push = (pawn_positions >> 8) & ~all_pieces;
        // Remove the pawns that are on the 1st rank
        single_push &= 0xFFFFFFFFFFFFFF00ULL;
        if (in_check) {
            single_push &= black_check_mask;
        }
        while(single_push) {
            int to = __builtin_ctzll(single_push);
            int from = to + 8;
            if ((1ULL << to) & black_pin_masks[from]) {
                move_t move = {static_cast<enumSquare>(from), static_cast<enumSquare>(to)};
                serialized_moves.push_back(move);
            }
            single_push &= single_push - 1;
        }
    }

    // Double push
    if (is_white) {
        constexpr uint64_t RANK_2 = 0x000000000000FF00ULL;
        uint64_t pawns_on_rank2 = pawn_positions & RANK_2;

        // first step must be empty (to rank 3)
        uint64_t one_step = (pawns_on_rank2 << 8) & ~all_pieces;

        // second step must also be empty (to rank 4)
        uint64_t double_push = (one_step << 8) & ~all_pieces;
        if(in_check) {
            double_push &= white_check_mask;
        }

        while (double_push) {
            int to = __builtin_ctzll(double_push);
            int from = to - 16;
            if ((1ULL << to) & white_pin_masks[from]) {
                move_t move = { static_cast<enumSquare>(from), static_cast<enumSquare>(to) };
                serialized_moves.push_back(move);
            }
            double_push &= double_push - 1;
        }
    } else {
        constexpr uint64_t RANK_7 = 0x00FF000000000000ULL;
        uint64_t pawns_on_rank7 = pawn_positions & RANK_7;

        // first step must be empty (to rank 6)
        uint64_t one_step = (pawns_on_rank7 >> 8) & ~all_pieces;

        // second step must also be empty (to rank 5)
        uint64_t double_push = (one_step >> 8) & ~all_pieces;
        if(in_check) {
            double_push &= black_check_mask;
        }

        while (double_push) {
            int to = __builtin_ctzll(double_push);
            int from = to + 16;
            if ((1ULL << to) & black_pin_masks[from]) {
                move_t move = { static_cast<enumSquare>(from), static_cast<enumSquare>(to) };
                serialized_moves.push_back(move);
            }
            double_push &= double_push - 1;
        }
    }

    // Prevents h-file pawn to wrap around to a-file
    uint64_t not_a_file = 0xFEFEFEFEFEFEFEFEULL;
    // Prevents a-file pawn to wrap around to h-file
    uint64_t not_h_file = 0x7F7F7F7F7F7F7F7FULL;
    // Captures
    const uint64_t enemy_pieces = all_pieces & ~pieces_of_color;
    if(is_white) {
        constexpr uint64_t RANK_8 = 0xFF00000000000000ULL;

        uint64_t right_captures = (pawn_positions << 9) & enemy_pieces & not_a_file;
        uint64_t left_captures  = (pawn_positions << 7) & enemy_pieces & not_h_file;

        if (in_check) { right_captures &= white_check_mask; left_captures &= white_check_mask; }

        // split
        uint64_t right_promo = right_captures & RANK_8;
        uint64_t left_promo  = left_captures  & RANK_8;
        right_captures &= ~RANK_8;
        left_captures  &= ~RANK_8;

        while(right_captures) {
            int to = __builtin_ctzll(right_captures);
            uint64_t mask = white_pin_masks[to - 9];
            if ((1ULL << to) & mask) {
                move_t move = {static_cast<enumSquare>(to - 9), static_cast<enumSquare>(to)};
                serialized_moves.push_back(move);
            }
            right_captures &= right_captures - 1;
        }
        while(left_captures) {
            int to = __builtin_ctzll(left_captures);
            uint64_t mask = white_pin_masks[to - 7];
            if ((1ULL << to) & mask) {
                move_t move = {static_cast<enumSquare>(to - 7), static_cast<enumSquare>(to)};
                serialized_moves.push_back(move);
            }
            left_captures &= left_captures - 1;
        }
        // promotion captures (new)
        while (right_promo) {
            int to = __builtin_ctzll(right_promo);
            int from = to - 9;
            if ((1ULL << to) & white_pin_masks[from]) {
                for (char promo : {QUEEN_PROMOTION, ROOK_PROMOTION, BISHOP_PROMOTION, KNIGHT_PROMOTION}) {
                    serialized_moves.push_back({static_cast<enumSquare>(from), static_cast<enumSquare>(to), promo});
                }
            }
            right_promo &= right_promo - 1;
        }
        while (left_promo) {
            int to = __builtin_ctzll(left_promo);
            int from = to - 7;
            if ((1ULL << to) & white_pin_masks[from]) {
                for (char promo : {QUEEN_PROMOTION, ROOK_PROMOTION, BISHOP_PROMOTION, KNIGHT_PROMOTION}) {
                    serialized_moves.push_back({static_cast<enumSquare>(from), static_cast<enumSquare>(to), promo});
                }
            }
            left_promo &= left_promo - 1;
        }
    }
    else {
        constexpr uint64_t RANK_1 = 0x00000000000000FFULL;

        uint64_t right_captures = (pawn_positions >> 7) & enemy_pieces & not_a_file;
        uint64_t left_captures  = (pawn_positions >> 9) & enemy_pieces & not_h_file;

        if (in_check) {
            right_captures &= black_check_mask;
            left_captures  &= black_check_mask;
        }

        // Split captures into promotion-captures and normal-captures
        uint64_t right_promo = right_captures & RANK_1;
        uint64_t left_promo  = left_captures  & RANK_1;

        right_captures &= ~RANK_1;
        left_captures  &= ~RANK_1;

        while(right_captures) {
            int to = __builtin_ctzll(right_captures);
            uint64_t mask = black_pin_masks[to + 7];
            if ((1ULL << to) & mask) {
                move_t move = {static_cast<enumSquare>(to + 7), static_cast<enumSquare>(to)};
                serialized_moves.push_back(move);
            }
            right_captures &= right_captures - 1;
        }
        while(left_captures) {
            int to = __builtin_ctzll(left_captures);
            uint64_t mask = black_pin_masks[to + 9];
            if ((1ULL << to) & mask) {
                move_t move = {static_cast<enumSquare>(to + 9), static_cast<enumSquare>(to)};
                serialized_moves.push_back(move);
            }
            left_captures &= left_captures - 1;
        }
        while (right_promo) {
            int to = __builtin_ctzll(right_promo);
            int from = to + 7;
            if ((1ULL << to) & black_pin_masks[from]) {
                for (char promo : {QUEEN_PROMOTION, ROOK_PROMOTION, BISHOP_PROMOTION, KNIGHT_PROMOTION}) {
                    move_t move = { static_cast<enumSquare>(from), static_cast<enumSquare>(to), promo };
                    serialized_moves.push_back(move);
                }
            }
            right_promo &= right_promo - 1;
        }

        while (left_promo) {
            int to = __builtin_ctzll(left_promo);
            int from = to + 9;
            if ((1ULL << to) & black_pin_masks[from]) {
                for (char promo : {QUEEN_PROMOTION, ROOK_PROMOTION, BISHOP_PROMOTION, KNIGHT_PROMOTION}) {
                    move_t move = { static_cast<enumSquare>(from), static_cast<enumSquare>(to), promo };
                    serialized_moves.push_back(move);
                }
            }
            left_promo &= left_promo - 1;
        }
    }

    // Promotions
    if(is_white) {
        uint64_t promotion_push = (pawn_positions << 8) & ~all_pieces & 0xFF00000000000000ULL;
        if(in_check) {
            promotion_push &= white_check_mask;
        }
        while(promotion_push) {
            int to = __builtin_ctzll(promotion_push);
            int from = to - 8;
            if ((1ULL << to) & white_pin_masks[from]) {
                for(char promo: {QUEEN_PROMOTION, ROOK_PROMOTION, BISHOP_PROMOTION, KNIGHT_PROMOTION}) {
                    move_t move = {static_cast<enumSquare>(from), static_cast<enumSquare>(to), promo};
                    serialized_moves.push_back(move);
                }
            }
            promotion_push &= promotion_push - 1;
        }
    }
    else {
        uint64_t promotion_push = (pawn_positions >> 8) & ~all_pieces & 0x00000000000000FFULL;
        if(in_check) {
            promotion_push &= black_check_mask;
        }
        while(promotion_push) {
            int to = __builtin_ctzll(promotion_push);
            int from = to + 8;
            if ((1ULL << to) & black_pin_masks[from]) {
                for(char promo: {QUEEN_PROMOTION, ROOK_PROMOTION, BISHOP_PROMOTION, KNIGHT_PROMOTION}) {
                    move_t move = {static_cast<enumSquare>(from), static_cast<enumSquare>(to), promo};
                    serialized_moves.push_back(move);
                }
            }
            promotion_push &= promotion_push - 1;
        }
    }
}

void chess_board::update_check_pin_masks() {
    recompute_check_mask(true);
    recompute_check_mask(false);
    recompute_pin_masks(white_king, true);
    recompute_pin_masks(black_king, false);

    white_in_check = white_check_mask != ~0ULL;
    black_in_check = black_check_mask != ~0ULL;
}

void chess_board::recompute_pin_masks(uint64_t king_of_colour, bool is_white) {
    auto& pin_masks = is_white ? white_pin_masks : black_pin_masks;
    std::fill(pin_masks.begin(), pin_masks.end(), ~0ULL);

    const uint64_t enemy_pieces  = is_white ? black_pieces  : white_pieces;
    const uint64_t own_pieces    = is_white ? white_pieces  : black_pieces;

    const uint64_t enemy_rooks   = is_white ? black_rooks   : white_rooks;
    const uint64_t enemy_bishops = is_white ? black_bishops : white_bishops;
    const uint64_t enemy_queens  = is_white ? black_queens  : white_queens;

    //std::ranges::fill(pin_masks, ~0ULL);

    int king_pos = __builtin_ctzll(king_of_colour);
    // --- compute rook rays from king (x-ray through own pieces: blockers = enemy only) ---
    uint64_t rook_rays = get_slider_attack_bitboard(king_pos, enemy_pieces, false);

    // --- compute bishop rays from king (same idea) ---
    uint64_t bishop_rays = get_slider_attack_bitboard(king_pos, enemy_pieces, true);

    uint64_t rook_pinners = rook_rays & (enemy_rooks | enemy_queens);
    uint64_t bishop_pinners = bishop_rays & (enemy_bishops | enemy_queens);

    auto handle_pinners = [&](uint64_t pinners) {
        while (pinners) {
            int pinner_pos = __builtin_ctzll(pinners);

            uint64_t between  = ray_between[king_pos][pinner_pos];
            uint64_t blockers = between & general_occupancy;

            // Pin: exactly one blocker and it's our piece.
            if (__builtin_popcountll(blockers) == 1 && (blockers & own_pieces)) {
                int pinned_pos = __builtin_ctzll(blockers);
                pin_masks[pinned_pos] = between | (1ULL << pinner_pos);
            }

            pinners &= pinners - 1;
        }
    };

    handle_pinners(rook_pinners);
    handle_pinners(bishop_pinners);
}

void chess_board::recompute_check_mask(bool is_white) {
    int king_pos = __builtin_ctzll(is_white ? white_king : black_king);
    uint64_t attackers = attacks_to_square(king_pos, is_white);
    uint64_t check_mask = 0ULL;
    int num_attackers = __builtin_popcountll(attackers);
    if (num_attackers == 0) {
        check_mask = ~0ULL; // No check, we can move anywhere
    } else if (num_attackers == 1) {
        int attacker_pos = __builtin_ctzll(attackers);
        check_mask |= (1ULL << attacker_pos); // Capturing the attacker is allowed

        // If the attacker is a slider, add the squares between king and attacker
        uint64_t between = ray_between[king_pos][attacker_pos];
        if (between) {
            check_mask |= between;
        }
    } else {
        check_mask = 0ULL; // Double check, all generated moves are going to be masked out except king moves
    }

    if (is_white) {
        white_check_mask = check_mask;
    } else {
        black_check_mask = check_mask;
    }
}


uint64_t chess_board::get_king_xray(int square, uint64_t blockers) {
    uint64_t occ = blockers & constants_generator::rmask(square);
    uint64_t hash = occ * rook_magic[square];
    int shift = 64 - constants_generator::rook_bits[square];
    uint64_t index = hash >> shift;
    uint64_t rook_attacks = rook_table[square][index];

    occ = blockers & constants_generator::bmask(square);
    hash = occ * bishop_magic[square];
    shift = 64 - constants_generator::bishop_bits[square];
    index = hash >> shift;
    uint64_t bishop_attacks = bishop_table[square][index];

    return rook_attacks | bishop_attacks;
}

uint64_t chess_board::get_opponent_attack_bitboard(bool is_white) {
    // Return the opponent's attack bitboard: if is_white==true return black attacks, else white attacks.
    bool attackers_are_white = !is_white;

    const uint64_t pawns   = attackers_are_white ? white_pawns   : black_pawns;
    const uint64_t knights = attackers_are_white ? white_knights : black_knights;
    const uint64_t bishops = attackers_are_white ? white_bishops : black_bishops;
    const uint64_t rooks   = attackers_are_white ? white_rooks   : black_rooks;
    const uint64_t queens  = attackers_are_white ? white_queens  : black_queens;
    const uint64_t kng     = attackers_are_white ? white_king    : black_king;

    const uint64_t occupancy_without_king = general_occupancy & ~(is_white ? white_king : black_king);

    uint64_t attacks = 0ULL;

    if (attackers_are_white) {
        attacks |= (pawns << 7) & 0x7F7F7F7F7F7F7F7FULL; // left capture
        attacks |= (pawns << 9) & 0xFEFEFEFEFEFEFEFEULL; // right capture
    } else {
        attacks |= (pawns >> 7) & 0xFEFEFEFEFEFEFEFEULL; // left capture
        attacks |= (pawns >> 9) & 0x7F7F7F7F7F7F7F7FULL; // right capture
    }

    // knights
    uint64_t k = knights;
    while(k) {
        int from = __builtin_ctzll(k);
        attacks |= knight[from];
        k &= k - 1;
    }

    // sliders
    add_slider(attacks, bishops, occupancy_without_king, true);
    add_slider(attacks, rooks, occupancy_without_king, false);
    add_slider(attacks, queens, occupancy_without_king, true);
    add_slider(attacks, queens, occupancy_without_king, false);

    // king
    uint64_t kg = kng;
    if(kg) {
        int pos = __builtin_ctzll(kg);
        attacks |= king[pos];
    }
    return attacks;
}

void chess_board::add_slider(uint64_t &attacks, uint64_t bb, uint64_t occupancy, bool bishop_like) {
    while(bb) {
        int s = __builtin_ctzll(bb);
        uint64_t occ = occupancy & (bishop_like ? constants_generator::bmask(s)
                                                : constants_generator::rmask(s));
        uint64_t hash = occ * (bishop_like ? bishop_magic[s] : rook_magic[s]);
        int shift = 64 - (bishop_like ? constants_generator::bishop_bits[s]
                                      : constants_generator::rook_bits[s]);
        uint64_t idx = hash >> shift;
        attacks |= bishop_like ? bishop_table[s][idx] : rook_table[s][idx];
        bb &= bb - 1;
    }
}

// Return bitboard of OPPONENT pieces that attack the given square.
uint64_t chess_board::attacks_to_square(int square, bool for_white) {
    // If for_white==true, return black pieces attacking this square.
    bool attackers_are_white = !for_white;

    const uint64_t pawns   = attackers_are_white ? white_pawns   : black_pawns;
    const uint64_t knights = attackers_are_white ? white_knights : black_knights;
    const uint64_t bishops = attackers_are_white ? white_bishops : black_bishops;
    const uint64_t rooks   = attackers_are_white ? white_rooks   : black_rooks;
    const uint64_t queens  = attackers_are_white ? white_queens  : black_queens;
    const uint64_t kng     = attackers_are_white ? white_king    : black_king;
    const uint64_t occupancy = general_occupancy;

    uint64_t attackers = 0ULL;

    // pawns
    if (attackers_are_white) {
        // White pawns attack diagonally up (towards rank 8)
        // A white pawn on (square-7) or (square-9) can attack our square
        if (square >= 7) {
            if ((square % 8) != 7 && (pawns & (1ULL << (square - 7)))) attackers |= 1ULL << (square - 7);
        }
        if (square >= 9) {
            if ((square % 8) != 0 && (pawns & (1ULL << (square - 9)))) attackers |= 1ULL << (square - 9);
        }
    } else {
        // Black pawns attack diagonally down (towards rank 1)
        // A black pawn on (square+7) or (square+9) can attack our square
        if (square <= 55) {
            if ((square % 8) != 0 && (pawns & (1ULL << (square + 7)))) attackers |= 1ULL << (square + 7);
        }
        if (square <= 53) {
            if ((square % 8) != 7 && (pawns & (1ULL << (square + 9)))) attackers |= 1ULL << (square + 9);
        }
    }

    // knights
    uint64_t knight_attacks = knight[square];
    attackers |= knights & knight_attacks;

    // bishops and queens (diagonal sliders)
    uint64_t bishop_rays = get_slider_attack_bitboard(square, occupancy, true);
    attackers |= (bishops | queens) & bishop_rays;

    // rooks and queens (straight sliders)
    uint64_t rook_rays = get_slider_attack_bitboard(square, occupancy, false);
    attackers |= (rooks | queens) & rook_rays;

    // king
    uint64_t king_attacks = king[square];
    attackers |= kng & king_attacks;

    return attackers;
}

uint64_t chess_board::get_slider_attack_bitboard(int square, uint64_t occupancy, bool bishop_like) const{
    if(bishop_like) {
        uint64_t occ = occupancy & constants_generator::bmask(square);
        uint64_t hash = occ * bishop_magic[square];
        int shift = 64 - constants_generator::bishop_bits[square];
        uint64_t index = hash >> shift;
        uint64_t bishop_rays = bishop_table[square][index];
        return bishop_rays;
    } else {
        uint64_t occ = occupancy & constants_generator::rmask(square);
        uint64_t hash = occ * rook_magic[square];
        int shift = 64 - constants_generator::rook_bits[square];
        uint64_t index = hash >> shift;
        uint64_t rook_rays = rook_table[square][index];
        return rook_rays;
    }
}

void chess_board::generate_white_moves(std::vector<move_t>& moves_location) {
    moves_location.clear();
    moves_location.reserve(218);

    generate_pawn_moves(white_pawns, general_occupancy, white_pieces, true, moves_location);
    generate_knight_moves(white_knights, white_pieces, true, moves_location);
    generate_rook_moves(white_rooks, general_occupancy, white_pieces, true, moves_location);
    generate_bishop_moves(white_bishops, general_occupancy, white_pieces, true, moves_location);
    generate_queen_moves(white_queens, general_occupancy, white_pieces, true, moves_location);
    generate_king_moves(white_king, white_pieces, true, moves_location);
}

void chess_board::generate_black_moves(std::vector<move_t>& moves_location) {
    moves_location.clear();
    moves_location.reserve(218);

    generate_pawn_moves(black_pawns, general_occupancy, black_pieces, false, moves_location);
    generate_knight_moves(black_knights, black_pieces, false, moves_location);
    generate_rook_moves(black_rooks, general_occupancy, black_pieces, false, moves_location);
    generate_bishop_moves(black_bishops, general_occupancy, black_pieces, false, moves_location);
    generate_queen_moves(black_queens, general_occupancy, black_pieces, false, moves_location);
    generate_king_moves(black_king, black_pieces, false, moves_location);
}

void chess_board::generate_all_moves() {
    update_check_pin_masks();
    generate_white_moves(white_moves);
    generate_black_moves(black_moves);
}


void chess_board::update_occupancies() {
    white_pieces = white_pawns | white_knights | white_rooks | white_bishops | white_queens | white_king;
    black_pieces = black_pawns | black_knights | black_rooks | black_bishops | black_queens | black_king;
    general_occupancy = white_pieces | black_pieces;
}


void chess_board::print() const {
    printing::print_board(this->general_occupancy);
}

void chess_board::handle_castling(uint64_t from, uint64_t to) {
    using enum enumSquare;
    int from_sq = __builtin_ctzll(from);
    int to_sq = __builtin_ctzll(to);
    if(!((from && white_king) || (from && black_king))) {
        return; // not a king move
    }
    // for white
    if(from_sq == std::to_underlying(e1) && to_sq == std::to_underlying(g1)) {
        move_piece_simple(1ULL << std::to_underlying(h1), 1ULL << std::to_underlying(f1));
    }
    else if(from_sq == std::to_underlying(e1) && to_sq == std::to_underlying(c1)) {
        move_piece_simple(1ULL << std::to_underlying(a1), 1ULL << std::to_underlying(d1));
    }
    // for black
    if(from_sq == std::to_underlying(e8) && to_sq == std::to_underlying(g8)) {
        move_piece_simple(1ULL << std::to_underlying(h8), 1ULL << std::to_underlying(f8));
    }
    else if(from_sq == std::to_underlying(e8) && to_sq == std::to_underlying(c8)) {
        move_piece_simple(1ULL << std::to_underlying(a8), 1ULL << std::to_underlying(d8));
    }
}

void chess_board::make_a_move(uint64_t from, uint64_t to, char promotion) {
    bool move_is_white = white_pawns & from;
    int to_sq = __builtin_ctzll(to);
    if(to_sq == std::to_underlying(ep_square) || static_cast<int>(promotion) == static_cast<int>(EN_PASSANT_CAPTURE)){
        if(move_is_white && (from & white_pawns)) { // white is moving
            black_pawns &= ~(1ULL << (to_sq - 8));
        }
        else if(!move_is_white && (from & black_pawns)) { // black is moving
            white_pawns &= ~(1ULL << (to_sq + 8));
        }
        move_piece_simple(from, to);
        return;
    }

    if(promotion == '\0') {
        move_piece_simple(from, to);
        return;
    }

    if(!promote_pawn(from, to, promotion)) {
        throw std::invalid_argument("invalid promotion");
    }
}

void chess_board::move_piece_simple(uint64_t from, uint64_t to) {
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

void chess_board::test_knight_generation() {
    std::cout << "\n=== Testing Knight Moves ===\n";
    auto one_knight = white_knights & -white_knights;
    std::vector<move_t> moves;
    generate_knight_moves(one_knight, white_pieces, true, moves);

    std::cout << "white_knights (bitboard):" << '\n';
    printing::print_board(white_knights);
    std::cout << "occupancy (white_pieces):" << '\n';
    printing::print_board(white_pieces);
    std::cout << "Knight moves generated: " << moves.size() << '\n';

    if (!moves.empty()) {
        std::cout << "Knight move destinations:" << '\n';
        for (const auto& move : moves) {
            std::cout << "From square " << static_cast<int>(move.from)
                      << " to square " << static_cast<int>(move.to) << ":" << '\n';
            printing::print_board(1ULL << static_cast<int>(move.to));
        }
    }
}

void chess_board::test_king_generation() {
    std::cout << "\n=== Testing King Moves ===\n";
    auto one_king = white_king & -white_king;
    std::vector<move_t> moves;
    generate_king_moves(one_king, white_pieces, true, moves);

    std::cout << "white_king (bitboard):" << '\n';
    printing::print_board(white_king);
    std::cout << "occupancy (white_pieces):" << '\n';
    printing::print_board(white_pieces);
    std::cout << "King moves generated: " << moves.size() << '\n';

    if (!moves.empty()) {
        std::cout << "King move destinations:" << '\n';
        for (const auto& move : moves) {
            std::cout << "From square " << static_cast<int>(move.from)
                      << " to square " << static_cast<int>(move.to) << ":" << '\n';
            printing::print_board(1ULL << static_cast<int>(move.to));
        }
    }
}

void chess_board::test_rook_generation() {
    // Custom scenario for sliding pieces (Rook)
    // White: rook e4 (28)
    // Friendly: white pawn e2 (12)
    // Enemies: black pawn e6 (44), black bishop g4 (30)
    white_rooks   = 1ULL << 28; // e4
    white_pawns   = 1ULL << 12; // e2
    white_knights = 0;
    white_bishops = 0;
    white_queens  = 0;
    black_pawns   = 1ULL << 44; // e6
    black_bishops = 1ULL << 30; // g4
    black_knights = 0;
    // white_king = white_king; // keep as is
    // black_king = black_king; // keep as is
    white_pieces = black_pieces = general_occupancy = 0;
    update_occupancies();

    std::cout << "\n=== Testing Rook Moves (blocking by friendly and enemy) ===\n";
    auto one_rook = white_rooks & -white_rooks;
    std::vector<move_t> moves;
    generate_rook_moves(one_rook, general_occupancy, white_pieces, true, moves);

    std::cout << "white_rooks:" << '\n';
    printing::print_board(white_rooks);
    std::cout << "general occupancy:" << '\n';
    printing::print_board(general_occupancy);
    std::cout << "Rook moves generated: " << moves.size() << '\n';

    if (!moves.empty()) {
        std::cout << "Rook move destinations:" << '\n';
        for (const auto& move : moves) {
            std::cout << "From " << static_cast<int>(move.from)
                      << " to " << static_cast<int>(move.to) << ":" << '\n';
            printing::print_board(1ULL << static_cast<int>(move.to));
        }
    }
}

void chess_board::test_bishop_generation() {
    // Same base as rook test but bishop on c3 (18)
    white_rooks   = 0;
    white_bishops = 1ULL << 18; // c3
    white_queens  = 0;
    white_knights = 1ULL << 26; // c4 blocking up-left
    white_pawns   = 1ULL << 12; // e2
    black_pawns   = 1ULL << 44; // e6
    black_bishops = 1ULL << 30; // g4
    black_knights = 0;
    white_king = white_king;
    black_king = black_king;
    white_pieces = black_pieces = general_occupancy = 0;
    update_occupancies();

    std::cout << "\n=== Testing Bishop Moves (same position) ===\n";
    auto one_bishop = white_bishops & -white_bishops;
    std::vector<move_t> moves;
    generate_bishop_moves(one_bishop, general_occupancy, white_pieces, true, moves);

    std::cout << "white_bishops:" << '\n';
    printing::print_board(white_bishops);
    std::cout << "general occupancy:" << '\n';
    printing::print_board(general_occupancy);
    std::cout << "Bishop moves generated: " << moves.size() << '\n';

    if (!moves.empty()) {
        std::cout << "Bishop move destinations:" << '\n';
        for (const auto& move : moves) {
            std::cout << "From " << static_cast<int>(move.from)
                      << " to " << static_cast<int>(move.to) << ":" << '\n';
            printing::print_board(1ULL << static_cast<int>(move.to));
        }
    }
}

void chess_board::test_queen_generation() {
    // Queen on d5 (35) with same blockers
    white_rooks   = 0;
    white_bishops = 0;
    white_queens  = 1ULL << 35; // d5
    white_knights = 1ULL << 26; // c4
    white_pawns   = 1ULL << 12; // e2
    black_pawns   = 1ULL << 44; // e6
    black_bishops = 1ULL << 30; // g4
    black_knights = 0;
    white_king = white_king;
    black_king = black_king;
    white_pieces = black_pieces = general_occupancy = 0;
    update_occupancies();

    std::cout << "\n=== Testing Queen Moves (same position) ===\n";
    auto one_queen = white_queens & -white_queens;
    std::vector<move_t> moves;
    generate_queen_moves(one_queen, general_occupancy, white_pieces, true, moves);

    std::cout << "white_queens:" << '\n';
    printing::print_board(white_queens);
    std::cout << "general occupancy:" << '\n';
    printing::print_board(general_occupancy);
    std::cout << "Queen moves generated: " << moves.size() << '\n';

    if (!moves.empty()) {
        std::cout << "Queen move destinations:" << '\n';
        for (const auto& move : moves) {
            std::cout << "From " << static_cast<int>(move.from)
                      << " to " << static_cast<int>(move.to) << ":" << '\n';
            printing::print_board(1ULL << static_cast<int>(move.to));
        }
    }
}

void chess_board::test_white_pawn_promotion() {
    std::cout << "\n=== Testing White Pawn Moves (with promotion) ===\n";
    white_pawns = 0; black_pawns = 0; white_bishops = 0; black_bishops = 0;
    white_rooks = black_rooks = 0; white_queens = black_queens = 0; white_knights = black_knights = 0;

    white_pawns |= 1ULL << 51;  // d7
    white_pawns |= 1ULL << 50;  // c7
    black_bishops |= 1ULL << 60; // e8

    white_pieces = black_pieces = general_occupancy = 0;
    update_occupancies();

    std::vector<move_t> moves;
    generate_pawn_moves(white_pawns, general_occupancy, white_pieces, true, moves);

    std::cout << "white_pawns:" << '\n';
    printing::print_board(white_pawns);
    std::cout << "general occupancy:" << '\n';
    printing::print_board(general_occupancy);
    std::cout << "White pawn moves generated: " << moves.size() << '\n';

    if (!moves.empty()) {
        std::cout << "White pawn moves (with promotions):" << '\n';
        for (const auto& move : moves) {
            std::cout << "Move: " << move.to_string();
            if (move.promotion_piece != NO_PROMOTION) {
                std::cout << " [PROMOTION: ";
                switch(move.promotion_piece) {
                    case 'q': std::cout << "Queen"; break;
                    case 'r': std::cout << "Rook"; break;
                    case 'b': std::cout << "Bishop"; break;
                    case 'n': std::cout << "Knight"; break;
                    default: std::cout << "Unknown"; break;
                }
                std::cout << "]";
            }
            std::cout << '\n';
        }
    }
}

void chess_board::test_black_pawn_promotion() {
    std::cout << "\n=== Testing Black Pawn Moves (with promotion) ===\n";
    white_pawns = 0; black_pawns = 0; white_bishops = 0; black_bishops = 0;
    white_rooks = black_rooks = 0; white_queens = black_queens = 0; white_knights = black_knights = 0;

    black_pawns |= 1ULL << 11;  // d2
    black_pawns |= 1ULL << 10;  // c2
    white_bishops |= 1ULL << 1;  // b1

    white_pieces = black_pieces = general_occupancy = 0;
    update_occupancies();

    std::vector<move_t> moves;
    generate_pawn_moves(black_pawns, general_occupancy, black_pieces, false, moves);

    std::cout << "black_pawns:" << '\n';
    printing::print_board(black_pawns);
    std::cout << "general occupancy:" << '\n';
    printing::print_board(general_occupancy);
    std::cout << "Black pawn moves generated: " << moves.size() << '\n';

    if (!moves.empty()) {
        std::cout << "Black pawn moves (with promotions):" << '\n';
        for (const auto& move : moves) {
            std::cout << "Move: " << move.to_string();
            if (move.promotion_piece != NO_PROMOTION) {
                std::cout << " [PROMOTION: ";
                switch(move.promotion_piece) {
                    case 'q': std::cout << "Queen"; break;
                    case 'r': std::cout << "Rook"; break;
                    case 'b': std::cout << "Bishop"; break;
                    case 'n': std::cout << "Knight"; break;
                    default: std::cout << "Unknown"; break;
                }
                std::cout << "]";
            }
            std::cout << '\n';
        }
    }
}

void chess_board::test_complex_position() {
    std::cout << "\n=== Testing Complex Position (FEN: 1nbqkbnr/2p1p1pp/8/1r1pP1K1/8/2P5/PP1P1PPP/RNBQ1BNR w k - 0 5) ===\n";

    std::cout << "\n=== Testing Complex Position (Corrected) ===\n";
    std::cout << "FEN: 1nbqkbnr/2p1p1pp/8/1r1pP1K1/8/2P5/PP1P1PPP/RNBQ1BNR w k d6 0 5\n";

    // 1. Clear all bitboards
    white_pawns = white_rooks = white_knights = white_bishops = white_queens = white_king = 0ULL;
    black_pawns = black_rooks = black_knights = black_bishops = black_queens = black_king = 0ULL;
    white_in_check = black_in_check = false;

    using enum enumSquare;
    using namespace std;
    // --- WHITE PIECES ---
    white_rooks |= (1ULL << to_underlying(a1))
            | (1ULL << to_underlying(h1)); // a1, h1
    white_knights |= (1ULL << to_underlying(b1))
            | (1ULL << to_underlying(g1)); // b1, g1
    white_bishops |= (1ULL << to_underlying(c1))
            | (1ULL << to_underlying(f1)); // c1, f1
    white_queens |= (1ULL << to_underlying(d1)); // d1

    // Pawns: Rank 2 + c3 + e5
    white_pawns |= (1ULL << to_underlying(a2))
            | (1ULL << to_underlying(b2))
            | (1ULL << to_underlying(c3))
            | (1ULL << to_underlying(d2))
            | (1ULL << to_underlying(e5))
            | (1ULL << to_underlying(f2))
            | (1ULL << to_underlying(g2))
            | (1ULL << to_underlying(h2));

    white_king |= (1ULL << to_underlying(g5)); // g5

    // --- BLACK PIECES ---
    // Rank 8: Knights, Queen, King, Rooks
    black_knights |= (1ULL << to_underlying(b8))
            | (1ULL << to_underlying(g8)); // b8, g8
    black_queens |= (1ULL << to_underlying(d8)); // d8
    black_king |= (1ULL << to_underlying(e8)); // e8
    black_rooks |= (1ULL << to_underlying(b5))
            | 1ULL << to_underlying(h8); // h8 (was missing)

    // IMPORTANT: Add the c8 Bishop so it attacks g4!
    black_bishops |= (1ULL << to_underlying(c8))
            | (1ULL << to_underlying(f8)); // c8, f8

    // Rank 7/5: Pawns + Rook b5
    black_pawns |= (1ULL << to_underlying(c8))
            | (1ULL << to_underlying(d5))
            | (1ULL << to_underlying(e7))
            | (1ULL << to_underlying(g7))
            | (1ULL << to_underlying(h7));

    // --- STATE UPDATE ---
    ep_square = d6;

    update_occupancies();
    update_check_pin_masks();

    std::cout << "\nWhite pieces:\n";
    std::cout << "King (g5):\n";    printing::print_board(white_king);
    std::cout << "Queen (d1):\n";   printing::print_board(white_queens);
    std::cout << "Rooks (a1, h1):\n";   printing::print_board(white_rooks);
    std::cout << "Bishops (c1, f1):\n"; printing::print_board(white_bishops);
    std::cout << "Knights (b1, g1):\n"; printing::print_board(white_knights);
    std::cout << "Pawns (a2,b2,d2,f2,g2,h2,c3,e5):\n";   printing::print_board(white_pawns);

    std::cout << "\nBlack pieces:\n";
    std::cout << "King (e8):\n";    printing::print_board(black_king);
    std::cout << "Queen (d8):\n";   printing::print_board(black_queens);
    std::cout << "Rooks (b5):\n";   printing::print_board(black_rooks);
    std::cout << "Bishops (f8):\n"; printing::print_board(black_bishops);
    std::cout << "Knights (b8, g8):\n"; printing::print_board(black_knights);
    std::cout << "Pawns (c7,e7,g7,h7,b5,d5):\n";   printing::print_board(black_pawns);

    // White to move per FEN
    std::cout << "\n=== Generating Moves (White to move) ===\n";
    generate_all_moves();

    // Categorize white moves
    std::vector<move_t> w_king, w_queen, w_rook, w_bishop, w_knight, w_pawn;
    for (const auto& mv : white_moves) {
        uint64_t from_bb = 1ULL << std::to_underlying(mv.from);
        if (from_bb & white_king)       w_king.push_back(mv);
        else if (from_bb & white_queens)  w_queen.push_back(mv);
        else if (from_bb & white_rooks)   w_rook.push_back(mv);
        else if (from_bb & white_bishops) w_bishop.push_back(mv);
        else if (from_bb & white_knights) w_knight.push_back(mv);
        else if (from_bb & white_pawns)   w_pawn.push_back(mv);
    }

    std::cout << "\n--- WHITE KING MOVES (" << w_king.size() << ") ---\n";
    for (const auto& mv : w_king) std::cout << "  " << mv.to_string() << '\n';

    std::cout << "\n--- WHITE QUEEN MOVES (" << w_queen.size() << ") ---\n";
    for (const auto& mv : w_queen) std::cout << "  " << mv.to_string() << '\n';

    std::cout << "\n--- WHITE ROOK MOVES (" << w_rook.size() << ") ---\n";
    for (const auto& mv : w_rook) std::cout << "  " << mv.to_string() << '\n';

    std::cout << "\n--- WHITE BISHOP MOVES (" << w_bishop.size() << ") ---\n";
    for (const auto& mv : w_bishop) std::cout << "  " << mv.to_string() << '\n';

    std::cout << "\n--- WHITE KNIGHT MOVES (" << w_knight.size() << ") ---\n";
    for (const auto& mv : w_knight) std::cout << "  " << mv.to_string() << '\n';

    std::cout << "\n--- WHITE PAWN MOVES (" << w_pawn.size() << ") ---\n";
    for (const auto& mv : w_pawn) {
        std::cout << "  " << mv.to_string() << '\n';
    }


    std::cout << "\n=== TOTAL WHITE MOVES: " << white_moves.size() << " ===\n";
}

void chess_board::test_ep_left_king_in_check() {
    white_pawns = white_rooks = white_knights = white_bishops = white_queens = white_king = 0ULL;
    black_pawns = black_rooks = black_knights = black_bishops = black_queens = black_king = 0ULL;
    white_in_check = black_in_check = false;
    using enum enumSquare;

    white_king |= 1ULL << std::to_underlying(g5);
    white_pawns |= 1ULL << std::to_underlying(e5);

    black_pawns |= 1ULL << std::to_underlying(d5);
    black_rooks |= 1ULL << std::to_underlying(b5);

    ep_square = d6;

    update_occupancies();
    update_check_pin_masks();

    generate_all_moves();
    for (const auto& mv : white_moves) {
        std::cout << "White move: " << mv.to_string() << '\n';
    }
    std::cout << "Total white moves: " << white_moves.size() << '\n';
}


undo_t chess_board::do_move(const move_t& m) {
    // 1) Snapshot current state
    undo_t u {
        white_pawns, white_rooks, white_knights, white_bishops, white_queens, white_king,
        black_pawns, black_rooks, black_knights, black_bishops, black_queens, black_king,
        white_in_check, black_in_check,
        ep_square,
    };

    // 2) Convert move_t squares to bitboard masks
    auto sq_from = std::to_underlying(m.from);
    auto sq_to   = std::to_underlying(m.to);
    const uint64_t from = 1ULL << sq_from;
    const uint64_t to   = 1ULL << sq_to;

    // 3) Apply move (make_a_move handles en passant, captures, and promotions)
    make_a_move(from, to, m.promotion_piece);

    ep_square = enumSquare::NUM_SQUARES;
    // if a pawn moves 2 squares forward, set en passant square
    if (std::abs(sq_from - sq_to) == 16 && ((white_pawns | black_pawns) & from)) {
        ep_square = static_cast<enumSquare>((sq_from + sq_to) / 2);
    }

    // 4) Refresh derived occupancies
    update_occupancies();

    return u;
}

void chess_board::undo_move(const undo_t& u) {
    // Restore piece bitboards
    white_pawns   = u.white_pawns;
    white_rooks   = u.white_rooks;
    white_knights = u.white_knights;
    white_bishops = u.white_bishops;
    white_queens  = u.white_queens;
    white_king    = u.white_king;
    white_in_check = u.white_in_check;

    black_pawns   = u.black_pawns;
    black_rooks   = u.black_rooks;
    black_knights = u.black_knights;
    black_bishops = u.black_bishops;
    black_queens  = u.black_queens;
    black_king    = u.black_king;
    ep_square     = u.ep_square;
    black_in_check = u.black_in_check;

    update_check_pin_masks();
    // Recompute derived fields
    update_occupancies();
}
