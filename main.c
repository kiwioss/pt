//cd ~/Desktop/kiwi/pt
//cc main.c pet.c save.c -o pet $(pkg-config --cflags --libs raylib)
//./pet

#include "raylib.h"
#include "pet.h"

int main(void) {
    const int winWidth = 60;
    const int winHeight = 60;
    float frameTime = 0.0f;
    int frame = 0;

    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_TRANSPARENT | FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_TOPMOST); //set before init as foundation
    InitWindow(winWidth, winHeight, "Kiwi Pet");

    Texture2D idle = LoadTexture("assets/idle.png");

    SetTextureFilter(idle, TEXTURE_FILTER_POINT);
    SetTargetFPS(12);

    while (!WindowShouldClose()){
        frameTime += GetFrameTime();

        BeginDrawing();

        ClearBackground(BLANK);
        DrawTexturePro(idle, (Rectangle){frame * 20, 0, 20 , (float)idle.height}, (Rectangle){0, 0, (float)winWidth, (float)winHeight}, (Vector2){0, 0}, 0, WHITE);

        if (frame == 4) {
            frame += 1;
            frameTime -= 0.1f;
        }
        else if (frameTime >= 0.25f){
            if (frame > 10) {
                frame = 0;
            }
            frame += 1;
            frameTime -= 0.25f;
        }


        EndDrawing();
    }

    UnloadTexture(idle);
    CloseWindow();

    return 0;
}