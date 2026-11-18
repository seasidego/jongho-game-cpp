#include <string>
#include "raylib.h"
#include "game.h"

constexpr int HUD_HEIGHT = 40;

int main() {
    // 오른쪽 -> 왼쪽으로 읽으므로 "10 = n" 순서로 붙이면 n = 10
    World world({
        "###########",
        "#P........#",
        "#.........#",
        "#...1=.n..#",
        "#.........#",
        "###########",
    }, {
        {'1', "10"},
    });

    const int winW = world.width() * TILE_SIZE;
    InitWindow(winW, world.height() * TILE_SIZE + HUD_HEIGHT, "CodingGame");
    SetTargetFPS(60);

    while (!WindowShouldClose()) {
        auto pressed = [](int key) { return IsKeyPressed(key) || IsKeyPressedRepeat(key); };

        if      (pressed(KEY_W)) world.tryMove(0, -1);
        else if (pressed(KEY_S)) world.tryMove(0,  1);
        else if (pressed(KEY_A)) world.tryMove(-1, 0);
        else if (pressed(KEY_D)) world.tryMove( 1, 0);

        BeginDrawing();
        ClearBackground(RAYWHITE);

        // 위쪽 변수 표시줄
        DrawRectangle(0, 0, winW, HUD_HEIGHT, DARKBLUE);
        int hx = 10;
        for (const auto& [name, value] : world.variables()) {
            std::string s = name + " = " + (value ? std::to_string(*value) : "none");
            DrawText(s.c_str(), hx, 10, 20, WHITE);
            hx += MeasureText(s.c_str(), 20) + 30;
        }

        // 맵
        for (int y = 0; y < world.height(); ++y) {
            for (int x = 0; x < world.width(); ++x) {
                int px = toPixel(x), py = HUD_HEIGHT + toPixel(y);

                if (world.isWall(x, y)) {
                    DrawRectangle(px, py, TILE_SIZE, TILE_SIZE, DARKGRAY);
                } else if (world.hasBlock(x, y)) {
                    DrawRectangle(px + 2, py + 2, TILE_SIZE - 4, TILE_SIZE - 4, BROWN);

                    const char* text = world.blockAt(x, y).c_str();
                    int fontSize = 24;
                    while (fontSize > 8 && MeasureText(text, fontSize) > TILE_SIZE - 8)
                        --fontSize;
                    int tw = MeasureText(text, fontSize);
                    DrawText(text, px + (TILE_SIZE - tw) / 2,
                             py + (TILE_SIZE - fontSize) / 2, fontSize, WHITE);
                }
                DrawRectangleLines(px, py, TILE_SIZE, TILE_SIZE, LIGHTGRAY);
            }
        }

        Tile p = world.player();
        DrawRectangle(toPixel(p.x) + 6, HUD_HEIGHT + toPixel(p.y) + 6,
                      TILE_SIZE - 12, TILE_SIZE - 12, BLUE);

        EndDrawing();
    }

    CloseWindow();
    return 0;
}