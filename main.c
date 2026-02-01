#include <stdlib.h>
#include "raylib.h"

#define FILENAME "tmp.png"

int main() {
    system("scrot -F "FILENAME" -o -s");

    InitWindow(0, 0, "Hello from raylib");

    Image image = LoadImage(FILENAME);
    Texture2D texture = LoadTextureFromImage(image);
    RenderTexture2D target =  LoadRenderTexture(image.width, image.height);
    // RenderTexture2D target =  LoadRenderTexture(image.width, image.height);

    SetWindowSize(image.width, image.height);
    int monitor = GetCurrentMonitor();
    int width = GetMonitorWidth(monitor);
    int height = GetMonitorHeight(monitor);
    Vector2 monitorPos = GetMonitorPosition(monitor);
    Vector2 pos = {
        .x = monitorPos.x + width / 2.0f - image.width / 2.0f,
        .y = monitorPos.y + height / 2.0f - image.height / 2.0f
    };
    SetWindowPosition(pos.x, pos.y);


    SetTargetFPS(120);
    while (!WindowShouldClose()) {
        // Update
        if (IsMouseButtonDown(MOUSE_LEFT_BUTTON)) {
            BeginTextureMode(target);
            DrawCircleV(GetMousePosition(), 1, RED);
            EndTextureMode();
        }

        // Draw
        BeginDrawing();
        if (IsKeyPressed(KEY_Q)) break;

        DrawTexture(texture, 0, 0, WHITE);
        DrawTextureRec(target.texture, (Rectangle){ 0, 0, (float)target.texture.width, (float)-target.texture.height }, (Vector2) { 0, 0 }, WHITE);
        EndDrawing();
    }
    TakeScreenshot(FILENAME);

    system("xclip -selection clipboard -t image/png "FILENAME);
    system("rm "FILENAME);

    UnloadTexture(texture);
    UnloadImage(image);
    CloseWindow();
    return 0;
}