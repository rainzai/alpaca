#include <raylib.h>

#include "gui.h"

void run() {
    GUI gui;

    while (!WindowShouldClose()) {

        if (IsMouseButtonPressed(MOUSE_BUTTON_LEFT)) {
            Vector2 pos = GetMousePosition();
            gui.click(pos);
        }

        BeginDrawing();
        ClearBackground(RAYWHITE);
        gui.draw();
        EndDrawing();
    }
}

int main() {
    SetConfigFlags(FLAG_WINDOW_HIGHDPI);
    InitWindow(board_size, board_size, "alpaca");
    SetTargetFPS(60);

    run();

    CloseWindow();
    return 0;
}
