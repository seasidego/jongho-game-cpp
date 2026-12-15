#include "raylib.h"
#include "game.h"

int main() {
    Game game;
    InitWindow(800, 600, "CodingGame");

    game.addBox(Box(200, 200, 50, 50, RED));
    game.addBox(Box(400, 300, 50, 50, GREEN));
    game.addBox(Box(100, 100, 50, 50, BLACK));
    

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        // DrawRectangle(350, 250, 100, 100, BLUE);
        game.getPlayer().move(game.getBodies());
        game.getPlayer().draw();
        game.drawBoxes();
        game.pushBoxes();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

