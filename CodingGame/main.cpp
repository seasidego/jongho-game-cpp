#include "raylib.h"
#include "game.h"

int main() {
    Game game;
    InitWindow(game.screenWidth_, game.screenHeight_, "CodingGame");

    
    while (!WindowShouldClose()) {
        BeginDrawing();
        ClearBackground(RAYWHITE);
        // DrawRectangle(350, 250, 100, 100, BLUE);
        game.getPlayer().move(game.getBodies());
        game.drawKeys();
        game.drawBoxes();
        game.drawDoors();
        game.pushBoxes();
        game.getPlayer().draw();
        game.drawUIs();
        game.drawTexts();
        game.checkEvents();
        game.changeValueDisplay();
        game.stageEffects();
        game.openTheDoor();
        game.changeStage();
        EndDrawing();
    }

    CloseWindow();
    return 0;
}

