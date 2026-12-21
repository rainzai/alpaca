#include "position.h"

#include <cctype>
#include <cmath>

Position::Position() {
    const char* back_row = "rnbqkbnr";

    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            board[row][col] = ' ';
        }
    }

    for (int col = 0; col < 8; col++) {
        board[0][col] = back_row[col];
        board[1][col] = 'p';
        board[6][col] = 'P';
        board[7][col] = std::toupper(back_row[col]);
    }
}

bool Position::is_legal(Square from, Square to) {
    // check turn
    if (!is_own_piece(from.row, from.col))
        return false;
    // castling (handles king safety)
    char piece = board[from.row][from.col];
    if (std::tolower(piece) == 'k' && std::abs(to.col - from.col) == 2)
        return can_castle(from, to);
    // piece rules only
    if (!is_pseudo_legal(from, to))
        return false;

    char moved = board[from.row][from.col];
    char captured = board[to.row][to.col];

    // try the move
    board[to.row][to.col] = moved;
    board[from.row][from.col] = ' ';

    bool check = in_check(get_side(moved));

    // undo
    board[from.row][from.col] = moved;
    board[to.row][to.col] = captured;

    return !check;
}

void Position::make_move(Square from, Square to) {
    // for castling: also move rook
    char piece = board[from.row][from.col];
    if (std::tolower(piece) == 'k' && std::abs(to.col - from.col) == 2) {
        int rook_from = (to.col == 6) ? 7 : 0;
        int rook_to = (to.col == 6) ? 5 : 3;
        board[to.row][rook_to] = board[to.row][rook_from];
        board[to.row][rook_from] = ' ';
    }

    board[to.row][to.col] = board[from.row][from.col];
    board[from.row][from.col] = ' ';

    // pawn promotion: always queen for now
    // TODO: pick piece to promote to
    if (std::tolower(piece) == 'p' && (to.row == 0 || to.row == 7))
        board[to.row][to.col] = (piece == 'P') ? 'Q' : 'q';

    side_to_move = (side_to_move == White) ? Black : White;

    update_castling_rights(from);
    update_castling_rights(to);
}

bool Position::is_own_piece(int row, int col) const {
    char piece = board[row][col];
    return piece != ' ' && get_side(piece) == side_to_move;
}

char Position::get_piece(int row, int col) const {
    return board[row][col];
}

bool Position::is_pseudo_legal(Square from, Square to) const {
    char piece = board[from.row][from.col];
    char target = board[to.row][to.col];

    // empty square or move is in place
    if (piece == ' ' || from == to)
        return false;
    // cant capture own piece
    if (target != ' ' && get_side(target) == get_side(piece))
        return false;

    switch (std::tolower(piece)) {
    case 'p':
        return is_legal_pawn(from, to);
    case 'n':
        return is_legal_knight(from, to);
    case 'b':
        return is_legal_bishop(from, to);
    case 'r':
        return is_legal_rook(from, to);
    case 'q':
        return is_legal_queen(from, to);
    case 'k':
        return is_legal_king(from, to);
    default:
        return false;
    }
}

bool Position::is_legal_pawn(Square from, Square to) const {
    char piece = board[from.row][from.col];
    Side side = std::isupper(piece) ? White : Black;

    int dir = (side == White) ? -1 : 1;
    int start_row = (side == White) ? 6 : 1;
    int dr = (to.row - from.row) * dir;
    int dc = std::abs(to.col - from.col);

    if (dr == 1 && dc == 0) {
        return board[to.row][to.col] == ' ';
    }
    if (dr == 2 && dc == 0 && from.row == start_row) {
        return is_path_clear(from, to) && board[to.row][to.col] == ' ';
    }
    // diagonal only when capturing
    if (dr == 1 && dc == 1) {
        return board[to.row][to.col] != ' ';
    }

    return false;
}

bool Position::is_legal_knight(Square from, Square to) const {
    int dr = std::abs(to.row - from.row);
    int dc = std::abs(to.col - from.col);

    return (dr == 1 && dc == 2) || (dr == 2 && dc == 1);
}

bool Position::is_legal_bishop(Square from, Square to) const {
    int dr = std::abs(to.row - from.row);
    int dc = std::abs(to.col - from.col);

    if (dr != dc) {
        return false;
    }

    return is_path_clear(from, to);
}

bool Position::is_legal_rook(Square from, Square to) const {
    int dr = std::abs(to.row - from.row);
    int dc = std::abs(to.col - from.col);

    if (dr == 0 || dc == 0) {
        return is_path_clear(from, to);
    }
    return false;
}

bool Position::is_legal_queen(Square from, Square to) const {
    return is_legal_bishop(from, to) || is_legal_rook(from, to);
}

bool Position::is_legal_king(Square from, Square to) const {
    int dr = std::abs(to.row - from.row);
    int dc = std::abs(to.col - from.col);

    return (dr <= 1 && dc <= 1);
}

bool Position::is_path_clear(Square from, Square to) const {
    int step_r = (to.row > from.row) - (to.row < from.row);
    int step_c = (to.col > from.col) - (to.col < from.col);

    int r = from.row + step_r;
    int c = from.col + step_c;

    while (r != to.row || c != to.col) {
        if (board[r][c] != ' ') {
            return false;
        }
        r += step_r;
        c += step_c;
    }
    return true;
}

bool Position::in_check(Side side) const {
    Side enemy = (side == White) ? Black : White;
    return is_square_attacked(find_king(side), enemy);
}

Square Position::find_king(Side side) const {
    char king = (side == White) ? 'K' : 'k';
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++)
            if (board[r][c] == king)
                return {r, c};
    return {-1, -1};
}

bool Position::is_square_attacked(Square sq, Side by) const {
    for (int r = 0; r < 8; r++)
        for (int c = 0; c < 8; c++) {
            char p = board[r][c];
            if (p == ' ' || get_side(p) != by)
                continue;

            if (std::tolower(p) == 'p') {
                // (needed for castling)
                // pawns attack diagonally even if the square is empty
                // is_pseudo_legal only allows that when capturing
                int dir = (by == White) ? -1 : 1;
                if (sq.row - r == dir && std::abs(sq.col - c) == 1)
                    return true;
            } else if (is_pseudo_legal({r, c}, sq)) {
                return true;
            }
        }
    return false;
}

bool Position::can_castle(Square from, Square to) const {
    Side side = get_side(board[from.row][from.col]);
    Side enemy = (side == White) ? Black : White;
    int starting_row = (side == White) ? 7 : 0;

    // king should be on starting square and stay in its starting row
    if (from.row != starting_row || to.row != starting_row || from.col != 4)
        return false;

    // cant castle out of check
    if (is_square_attacked({starting_row, 4}, enemy))
        return false;

    // kingside
    // f and g should be empty and not attacked
    if (to.col == 6)
        return can_castle_kingside[side] && board[starting_row][5] == ' ' &&
               board[starting_row][6] == ' ' && !is_square_attacked({starting_row, 5}, enemy) &&
               !is_square_attacked({starting_row, 6}, enemy);
    // queenside
    // b, c, and d should be empty, c and d should not be attacked
    if (to.col == 2)
        return can_castle_queenside[side] && board[starting_row][1] == ' ' &&
               board[starting_row][2] == ' ' && board[starting_row][3] == ' ' &&
               !is_square_attacked({starting_row, 3}, enemy) &&
               !is_square_attacked({starting_row, 2}, enemy);

    return false;
}

void Position::update_castling_rights(Square sq) {
    if (sq == Square{7, 4})
        can_castle_kingside[White] = can_castle_queenside[White] = false;
    if (sq == Square{7, 7})
        can_castle_kingside[White] = false;
    if (sq == Square{7, 0})
        can_castle_queenside[White] = false;
    if (sq == Square{0, 4})
        can_castle_kingside[Black] = can_castle_queenside[Black] = false;
    if (sq == Square{0, 7})
        can_castle_kingside[Black] = false;
    if (sq == Square{0, 0})
        can_castle_queenside[Black] = false;
}

Side Position::get_side(char piece) const {
    return std::isupper(piece) ? White : Black;
}
