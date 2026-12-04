#include "raylib.h"
#include "pet.h"
#include <stdio.h>

int main(void) {
    //PreloopConstants------------------------------------------------------------------------------------------------------------------
    const int winWidth = 60;
    const int winHeight = 60;
    float frameTime = 0.0f;
    int frame = 0;
    State state = idle;
    float animations[stateCount][12] = {
        {0.25f, 0.25f, 0.25f, 0.25f, 0.1f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f}, //idle
        {0.2f, 0.2f, 0.2f, 0.2f}, //walk
        {0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f, 0.25f}, //happy
        {0.2f, 0.2f, 0.2f, 0.2f}, //held
        {0.25f, 0.25f, 0.25f, 0.25f}, //listen
        {0.25f, 0.25f, 0.25f, 0.25f}, //sleep
        {0.1f, 0.1f}, //fall
        {0.1f, 0.1f, 0.1f, 0.1f, 0.1f, 0.1f}, //error
        {0.15f, 0.15f, 0.15f, 0.15f, 0.15f, 0.15f}, //speak
        {1.25f, 1.25f, 1.25f, 1.25f, 1.25f, 1.25f, 1.25f, 1.25f}, //train
        {0.5f, 0.5f, 0.5f, 0.5f, 0.5f, 0.5f}, //think
    };

    //WindowSetup------------------------------------------------------------------------------------------------------------------
    SetConfigFlags(FLAG_VSYNC_HINT | FLAG_WINDOW_TRANSPARENT | FLAG_WINDOW_UNDECORATED | FLAG_WINDOW_TOPMOST); //set before init as foundation
    InitWindow(winWidth, winHeight, "Kiwi Pet");
    const int screenWidth = GetMonitorWidth(0);
    const int screenHeight = GetMonitorHeight(0);
    SetWindowPosition((screenWidth / 2), (screenHeight / 2));

    //Textures------------------------------------------------------------------------------------------------------------------
    Texture2D textures[stateCount];
    const char *names[stateCount] = {"idle", "walk", "happy", "held", "listen", "sleep", "fall", "error", "speak", "train", "think"};
    for (int i = 0; i < stateCount; i++) {
        char path[64];
        snprintf(path, sizeof(path), "assets/%s.png", names[i]);
        textures[i] = LoadTexture(path);
    }

    //LoopSetup------------------------------------------------------------------------------------------------------------------
    for (int i = 0; i < stateCount; i++) {
        SetTextureFilter(textures[i], TEXTURE_FILTER_POINT);
    }
    SetTargetFPS(30);

    //WindowLoop------------------------------------------------------------------------------------------------------------------
    while (!WindowShouldClose()){
        //LoopReset------------------------------------------------------------------------------------------------------------------
        Vector2 winPosition = GetWindowPosition();
        frameTime += GetFrameTime();
        
        //StateDetection------------------------------------------------------------------------------------------------------------------
        if (winPosition.y < (screenHeight - 55)) {
            state = fall;
        }
        if ((winPosition.y >= (screenHeight - 55)) && state != walk) {
            state = idle;
        }

        //FrameUpdate------------------------------------------------------------------------------------------------------------------
        BeginDrawing();

        ClearBackground(BLANK);
        DrawTexturePro(textures[state], (Rectangle){frame * 20, 0, 20 , (float)textures[state].height}, (Rectangle){0, 0, (float)winWidth, (float)winHeight}, (Vector2){0, 0}, 0, WHITE);

        if (frameTime >= animations[state][frame]) {
            frameTime -= animations[state][frame];
            frame += 1;
            if (state == walk) {
                SetWindowPosition(winPosition.x + 6, winPosition.y);
            }
        }

        if (frame >= textures[state].width / 20) {
            if (state == walk) {
                SetWindowPosition(winPosition.x + 6, winPosition.y);
            }
            frame = 0;
            frameTime = 0;
        }

        if (state == fall) {
            if (winPosition.y + 15 > (screenHeight - 55)) {
                SetWindowPosition(winPosition.x, screenHeight - 55);
            }
            else {
                SetWindowPosition(winPosition.x, winPosition.y + 5);
            }
        }

        if (state == idle) {
            SetWindowPosition(winPosition.x, screenHeight - 55);
        }

        EndDrawing();
    }

    //UnloadWindow------------------------------------------------------------------------------------------------------------------
    for (int i = 0; i < stateCount; i++) {
        UnloadTexture(textures[i]);
    }
    CloseWindow();
    return 0;
}