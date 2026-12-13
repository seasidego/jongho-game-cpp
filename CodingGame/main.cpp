#include "raylib.h"
#include "game.h"

int main() {
    Game game;
    InitWindow(800, 600, "CodingGame");

    
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        // DrawRectangle(350, 250, 100, 100, BLUE);
        game.getPlayer().move();
        game.getPlayer().draw();
        game.drawBoxes();
        game.pushBoxes(game.getBodies());
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

