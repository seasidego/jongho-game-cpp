#include "raylib.h"
#include "game.h"

int main() {
    Game game;
    InitWindow(game.screenWidth_, game.screenHeight_, "CodingGame");

    game.addBox(Box(0, 0, 50, 50, BLACK, BodyType::CannotBePushed, "n", 30, WHITE));
    game.addBox(Box(50, 0, 50, 50, BLACK, BodyType::CannotBePushed, "=", 30, WHITE));
    game.addBox(Box(100, 0, 50, 50, BLACK, BodyType::CannotBePushed, "0", 30, WHITE, BoxType::DisplayValue));
    game.addBox(Box(150, 0, 400, 50, BLACK, BodyType::CannotBePushed, " ", 30, WHITE));

    game.addBox(Box(0, 50, 50, 50, GRAY, BodyType::CannotBePushed, "if", 30, BLACK));
    game.addBox(Box(50, 50, 50, 50, GRAY, BodyType::CannotBePushed, "n", 30, BLACK));
    game.addBox(Box(100, 50, 50, 50, GRAY, BodyType::CannotBePushed, "==", 30, BLACK));
    game.addBox(Box(150, 50, 50, 50, GRAY, BodyType::CannotBePushed, "5", 30, BLACK));
    game.addBox(Box(200, 50, 50, 50, GRAY, BodyType::CannotBePushed, ":", 30, BLACK));
    game.addBox(Box(250, 50, 50, 50, GRAY, BodyType::CannotBePushed, "print", 20, BLACK));
    game.addBox(Box(300, 50, 50, 50, GRAY, BodyType::CannotBePushed, "n", 30, BLACK));

    game.addBox(Box(300, 300, 50, 50, GRAY, BodyType::CanBePushed, "n", 30, BLACK, BoxType::Value));
    game.addBox(Box(200, 200, 50, 50, GRAY, BodyType::CanBePushed, "=", 30, BLACK, BoxType::Assignment));
    game.addBox(Box(400, 300, 50, 50, GRAY, BodyType::CanBePushed, "5", 30, BLACK, BoxType::Number));

    game.addBox(Box(1000, 300, 50, 50, GRAY, BodyType::CannotBePushed, "->", 30, BLACK, BoxType::Printer));

    game.addKey(Box(800, 100, 50, 50, YELLOW, BodyType::CanGoThrough, "K", 30, BLACK, BoxType::Key));
    game.addBox(Box(1100, 500, 50, 50, BLACK, BodyType::CannotBePushed, "D", 30, WHITE, BoxType::Door));

    for (int i = 0; i < 11; ++i) {
        game.addBox(Box(500, 50 * i, 50, 50, BLACK, BodyType::CannotBePushed, "", 20, BLACK));
    }

    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        // DrawRectangle(350, 250, 100, 100, BLUE);
        game.getPlayer().move(game.getBodies());
        game.drawKeys();
        game.drawBoxes();
        game.drawTexts();
        game.pushBoxes();
        game.getPlayer().draw();
        game.checkEvents();
        game.changeValueDisplay();
        game.stageEffects();
        game.openTheDoor();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

