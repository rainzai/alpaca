#include "gui.h"

#include <cctype>
#include <cstdio>

GUI::GUI() {
    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    InitWindow(board_size, board_size, "alpaca");
    SetTargetFPS(60);

    load_textures();
}

GUI::~GUI() {
    for (int i = 0; i < 12; i++) {
        UnloadTexture(textures[i]);
    }

    CloseWindow();
}

void GUI::run() {
    while (!WindowShouldClose()) {
        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT))
            click(GetMousePosition());

        BeginDrawing();
        ClearBackground(RAYWHITE);
        draw();
        EndDrawing();
    }
}

void GUI::draw() {
    for (int row = 0; row < 8; row++) {
        for (int col = 0; col < 8; col++) {
            Color color = ((row + col) % 2 == 0) ? light_color : dark_color;
            DrawRectangle(col * square_size, row * square_size, square_size, square_size, color);

            if (is_highlighted(row, col)) {
                DrawRectangle(col * square_size, row * square_size, square_size, square_size,
                              highlight_color);
            }

            int i = get_texture_index(position.get_piece(row, col));
            if (i >= 0) {
                float scale = (float)square_size / textures[i].width;
                Vector2 pos = {(float)(col * square_size), (float)(row * square_size)};
                DrawTextureEx(textures[i], pos, 0.0f, scale, WHITE);
            }

            if (square_selected && position.is_legal(selected_square, {row, col})) {
                draw_move_marker(row, col);
            }
        }
    }
}

void GUI::click(Vector2 pos) {
    int col = pos.x / square_size;
    int row = pos.y / square_size;
    Square sq = {row, col};

    if (position.is_own_piece(row, col)) {
        selected_square = sq;
        square_selected = true;
    } else if (square_selected && position.is_legal(selected_square, sq)) {
        position.make_move(selected_square, sq);
        last_move_from = selected_square;
        last_move_to = sq;
        square_selected = false;
    }
}

void GUI::load_textures() {
    for (int i = 0; i < 12; i++) {
        char piece = pieces[i];
        char color = std::isupper(piece) ? 'w' : 'b';

        char path[64];
        std::snprintf(path, sizeof(path), "../assets/%c%c.png", color, std::tolower(piece));

        textures[i] = LoadTexture(path);
        SetTextureFilter(textures[i], TEXTURE_FILTER_BILINEAR);
    }
}

bool GUI::is_highlighted(int row, int col) const {
    if (square_selected && row == selected_square.row && col == selected_square.col)
        return true;
    if (row == last_move_from.row && col == last_move_from.col)
        return true;
    if (row == last_move_to.row && col == last_move_to.col)
        return true;
    return false;
}

int GUI::get_texture_index(char piece) const {
    for (int i = 0; i < 12; i++) {
        if (pieces[i] == piece)
            return i;
    }
    return -1;
}

void GUI::draw_move_marker(int row, int col) const {
    Vector2 center = {col * square_size + square_size / 2.0f,
                      row * square_size + square_size / 2.0f};

    if (position.get_piece(row, col) == ' ') {
        DrawCircleV(center, square_size * 0.16f, move_color);
    } else {
        DrawRing(center, square_size * 0.40f, square_size * 0.48f, 0, 360, 0, move_color);
    }
}