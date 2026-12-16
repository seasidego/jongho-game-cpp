#include "raylib.h"
#include "game.h"

int main() {
    Game game;
    InitWindow(game.screenWidth_, game.screenHeight_, "CodingGame");

    game.addBox(Box(300, 300, 50, 50, ORANGE, BodyType::CanGoThrough));
    game.addBox(Box(200, 200, 50, 50, RED, BodyType::CanBePushed));
    game.addBox(Box(400, 300, 50, 50, GREEN, BodyType::CanBePushed));
    game.addBox(Box(100, 100, 50, 50, PURPLE, BodyType::CanBePushed));



    for (int i = 0; i < 11; ++i) {
        game.addBox(Box(500, 50 * i, 50, 50, BLACK, BodyType::CannotBePushed));
    }

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        // DrawRectangle(350, 250, 100, 100, BLUE);
        game.getPlayer().move(game.getBodies());
        game.drawBoxes();
        game.pushBoxes();
        game.getPlayer().draw();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

