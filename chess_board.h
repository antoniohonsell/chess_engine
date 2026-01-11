//
// Created by alex on 30.11.25.
//

#ifndef CHESS_BOARD_H
#define CHESS_BOARD_H
#include <array>
#include <cstdint>
#include <vector>
#include <memory_resource>
#include "enumSquare.h"
#include <string>
#include <utility>

inline extern const char NO_PROMOTION = '\0';
inline extern const char QUEEN_PROMOTION = 'q';
inline extern const char ROOK_PROMOTION = 'r';
inline extern const char BISHOP_PROMOTION = 'b';
inline extern const char KNIGHT_PROMOTION = 'n';

// Stores the enum coordinates of a move
typedef struct {
    enumSquare from;
    enumSquare to;
    int promotion_piece = NO_PROMOTION;

    std::string to_string() const {
        auto ufrom = std::to_underlying(from);
        auto uto   = std::to_underlying(to);

        auto sq_to_str = [](int sq) {
            char file = char('a' + (sq & 7));
            char rank = char('1' + (sq >> 3));
            std::string s;
            s += file;
            s += rank;
            return s;
        };

        std::string ret = sq_to_str(ufrom) + sq_to_str(uto);
        if (promotion_piece != '\0') ret += char(promotion_piece);
        return ret;
    }
} move_t;


struct undo_t {
    uint64_t white_pawns;
    uint64_t white_rooks;
    uint64_t white_knights;
    uint64_t white_bishops;
    uint64_t white_queens;
    uint64_t white_king;

    uint64_t black_pawns;
    uint64_t black_rooks;
    uint64_t black_knights;
    uint64_t black_bishops;
    uint64_t black_queens;
    uint64_t black_king;

    bool white_castle_king;
    bool white_castle_queenside;
    bool black_castle_king;
    bool black_castle_queenside;
    int en_passant_sq;
};

enum class PromotionPiece {
    None,
    Queen,
    Rook,
    Bishop,
    Knight
};

class chess_board {

public:

    explicit chess_board(std::pmr::vector<uint64_t> board, std::pmr::vector<char> promos) ;

    void serialize_bitboard(uint64_t attacks, int from, std::vector<move_t>& serialized_moves, bool is_white);

    void generate_knight_moves(uint64_t knight_positions, uint64_t pieces_of_color, bool is_white, std::vector<move_t>& moves);

    void generate_king_moves(uint64_t king_position, uint64_t pieces_of_color, bool is_white, std::vector<move_t>& moves);
    void generate_king_casteling(uint64_t king_position, uint64_t pieces_of_color, bool is_white, std::vector<move_t>& moves);

    void generate_rook_moves(uint64_t rook_positions, uint64_t all_pieces, uint64_t pieces_of_color, bool is_white, std::vector<move_t>& moves);

    void generate_bishop_moves(uint64_t bishop_positions, uint64_t all_pieces, uint64_t pieces_of_color, bool is_white, std::vector<move_t>& moves);

    void generate_queen_moves(uint64_t queen_position, uint64_t all_pieces, uint64_t pieces_of_color, bool is_white, std::vector<move_t>& moves);

    void generate_pawn_moves(uint64_t pawn_positions, uint64_t all_pieces, uint64_t pieces_of_color, bool is_white, std::vector<move_t>& moves);

    uint64_t get_opponent_attack_bitboard(bool is_white);

    void add_slider(uint64_t &attacks, uint64_t bb, uint64_t occupancy, bool bishop_like);

    uint64_t attacks_to_square(int square, bool for_white);

    uint64_t get_slider_attack_bitboard(int square, uint64_t occupancy, bool bishop_like);

    void update_check_pin_masks();

    void recompute_pin_masks(uint64_t king_of_colour, bool is_white);

    void recompute_check_mask(bool is_white);

    // Helper for legalization of moves
    uint64_t get_king_xray(int square, uint64_t blockers);

    void generate_white_moves();

    void generate_black_moves();

    void generate_all_moves();

    void update_occupancies();


    void print() const;

    void print_queens() const;

    // These test functions are coded by copilot and verified by krystof
    // --- test helpers ---
    void test_knight_generation();
    void test_king_generation();
    void test_rook_generation();
    void test_bishop_generation();
    void test_queen_generation();
    void test_white_pawn_promotion();
    void test_black_pawn_promotion();
    void test_complex_position();

    undo_t do_move(const move_t& m);
    void undo_move(const undo_t& u);

    uint64_t perft(int depth, bool white_to_move);
    uint64_t perft_divide(int depth, bool white_to_move);



// private:

    std::vector<move_t> white_moves = {};
    std::vector<move_t> black_moves = {};

    // Hold pin masks for every position on the board
    std::array<uint64_t, 64> white_pin_masks = {};
    std::array<uint64_t, 64> black_pin_masks = {};

    uint64_t general_occupancy = 0;

    uint64_t white_check_mask = 0xFFFFFFFFFFFFFFFF;
    uint64_t white_pawns = 0;
    uint64_t white_rooks = 0;
    uint64_t white_knights = 0;
    uint64_t white_bishops = 0;
    uint64_t white_queens = 0;
    uint64_t white_king = 0;

    uint64_t white_pieces = 0;
    bool white_in_check = false;

    uint64_t black_check_mask = 0xFFFFFFFFFFFFFFFF;
    uint64_t black_pawns = 0;
    uint64_t black_rooks = 0;
    uint64_t black_knights = 0;
    uint64_t black_bishops = 0;
    uint64_t black_queens = 0;
    uint64_t black_king = 0;

    uint64_t black_pieces = 0;
    bool black_in_check = false;

    bool white_can_castle_kingside  = true;
    bool white_can_castle_queenside = true;
    bool black_can_castle_kingside  = true;
    bool black_can_castle_queenside = true;

    int en_passant_sq = -1;


    std::array<uint64_t*, 12> piece_moves{
        &white_pawns, &white_rooks, &white_knights, &white_bishops,
        &white_queens, &white_king,
        &black_pawns, &black_rooks, &black_knights, &black_bishops,
        &black_queens, &black_king
    };

    void make_a_move(uint64_t from, uint64_t to, char promotion);

    bool promote_pawn(uint64_t from, uint64_t to, char promotion);

    void move_piece_simple(uint64_t from, uint64_t to);

    void update_castling_rights(uint64_t from, uint64_t to);
};



#endif //CHESS_BOARD_H
