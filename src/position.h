#pragma once

struct Square {
    int row;
    int col;

    bool operator==(const Square& other) const {
        return row == other.row && col == other.col;
    }
};

enum Side { White, Black };

class Position {
public:
    Position();

    bool is_legal(Square from, Square to);
    void make_move(Square from, Square to);
    bool is_own_piece(int row, int col) const;
    char get_piece(int row, int col) const;

private:
    char board[8][8];
    Side side_to_move = White;

    // indexed by Side enum
    bool can_castle_kingside[2] = {true, true};
    bool can_castle_queenside[2] = {true, true};

    // piece rules only (ignores turn and king safety)
    bool is_pseudo_legal(Square from, Square to) const;
    bool is_legal_pawn(Square from, Square to) const;
    bool is_legal_knight(Square from, Square to) const;
    bool is_legal_bishop(Square from, Square to) const;
    bool is_legal_rook(Square from, Square to) const;
    bool is_legal_queen(Square from, Square to) const;
    bool is_legal_king(Square from, Square to) const;
    bool is_path_clear(Square from, Square to) const;

    bool in_check(Side side) const;
    Square find_king(Side side) const;
    bool is_square_attacked(Square sq, Side by) const;

    bool can_castle(Square from, Square to) const;
    void update_castling_rights(Square sq);

    Side get_side(char piece) const;
};
