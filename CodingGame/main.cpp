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
        game.getBox().draw();
        game.getBox().pushed(game.getPlayer().getBody());
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

