#pragma once

#include <raylib.h>

#include "position.h"

class GUI {
public:
    GUI();
    ~GUI();

    void run();

private:
    static constexpr int board_size = 768;
    static constexpr int square_size = board_size / 8;

    Position position;

    // pieces[i] belongs to textures[i]
    // could (probably should) use hashmap instead
    const char* pieces = "PNBRQKpnbrqk";
    Texture2D textures[12];

    Color light_color = {233, 215, 180, 255};
    Color dark_color = {177, 137, 103, 255};
    Color highlight_color = {255, 255, 96, 127};
    Color move_color = {0, 0, 0, 36};

    bool square_selected = false;
    Square selected_square = {-1, -1};
    Square last_move_from = {-1, -1};
    Square last_move_to = {-1, -1};

    void draw();
    void click(Vector2 pos);

    void load_textures();
    bool is_highlighted(int row, int col) const;
    int get_texture_index(char piece) const;
    void draw_move_marker(int row, int col) const;
};