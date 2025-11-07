#ifndef NDEBUG
#endif
#include "raylib.h"
#include <vld.h>
#include <stdio.h>
#include <math.h>

int main(void)
{
    const int screenW = 800;
    const int screenH = 450;
    InitWindow(screenW, screenH, "MavisUnidad4 - Movimiento y entradas");
    InitAudioDevice();
    SetTargetFPS(60);

    Color fondoA = BLUE;
    Color fondoB = YELLOW;
    Color fondo = fondoA;
    Color texto = DARKPURPLE;

    TraceLog(LOG_INFO, "Working Directory: %s", GetWorkingDirectory());

    Texture2D sprite = LoadTexture("assets/pngwing.com.png");
    if (sprite.id == 0)
    {
        TraceLog(LOG_ERROR, "No se pudo cargar 'assets/pngwing.com.png'");
        CloseAudioDevice();
        CloseWindow();
        return -1;
    }

    Sound jumpSnd = LoadSound("assets/unidad 4 - mavi.wav");
    if (jumpSnd.frameCount == 0) TraceLog(LOG_WARNING, "No se pudo cargar sonido (o es vacio)");

    SetTextureFilter(sprite, TEXTURE_FILTER_BILINEAR);

    Vector2 pos = { 200.0f, 300.0f };
    const Vector2 startPos = { 200.0f, 300.0f };
    float scale = 0.2f;
    float rotation = 0.0f;
    Color tint = WHITE;

    Vector2 pos2 = { 550.0f, 225.0f };
    float rot2 = 0.0f;
    float scale2 = 0.2f;

    float speed = 250.0f;
    bool isJumping = false;
    float jumpTimer = 0.0f;
    const float jumpDuration = 0.5f;
    const float jumpHeight = 120.0f;

    bool showMessage = false;
    Rectangle button = { 650, 20, 120, 40 };

    float spriteW = (float)sprite.width;
    float spriteH = (float)sprite.height;

    SetSoundVolume(jumpSnd, 0.6f);

    while (!WindowShouldClose())
    {
        float delta = GetFrameTime();

        if (IsKeyDown(KEY_RIGHT)) pos.x += speed * delta;
        if (IsKeyDown(KEY_LEFT))  pos.x -= speed * delta;
        if (IsKeyDown(KEY_DOWN)) pos.y += speed * delta;
        if (IsKeyDown(KEY_UP))  pos.y -= speed * delta;

        if (IsKeyPressed(KEY_SPACE) && !isJumping)
        {
            isJumping = true;
            jumpTimer = 0.0f;
            if (jumpSnd.frameCount > 0) PlaySound(jumpSnd);
        }

        if (IsKeyPressed(KEY_R))
        {
            pos = startPos;
            isJumping = false;
            jumpTimer = 0.0f;
            scale = 0.2f;
            rotation = 0.0f;
            tint = WHITE;
        }

        if (IsKeyPressed(KEY_M)) showMessage = !showMessage;

        if (isJumping)
        {
            jumpTimer += delta;
            float t = jumpTimer / jumpDuration;
            if (t > 1.0f) t = 1.0f;
            if (jumpTimer >= jumpDuration)
            {
                isJumping = false;
                jumpTimer = 0.0f;
            }
            scale = 0.25f + 0.15f * (1.0f - fabsf(0.5f - t) * 2.0f);
        }

        rot2 += 90.0f * delta;
        if (rot2 >= 360.0f) rot2 -= 360.0f;

        if (IsMouseButtonPressed(MOUSE_LEFT_BUTTON))
        {
            Vector2 m = GetMousePosition();
            if (CheckCollisionPointRec(m, button)) fondo = (fondo.r == fondoA.r && fondo.g == fondoA.g && fondo.b == fondoA.b) ? fondoB : fondoA;
        }

        float drawW = spriteW * scale;
        float drawH = spriteH * scale;

        float drawOffsetY = 0.0f;
        if (isJumping)
        {
            float t = jumpTimer / jumpDuration;
            if (t > 1.0f) t = 1.0f;
            drawOffsetY = -(4.0f * jumpHeight * t * (1.0f - t));
        }

        if (pos.x < 0) pos.x = 0;
        if (pos.y < 0) pos.y = 0;
        if (pos.x > screenW - drawW) pos.x = screenW - drawW;
        if (pos.y > screenH - drawH) pos.y = screenH - drawH;

        BeginDrawing();
        ClearBackground(fondo);

        DrawRectangleRec(button, Fade(DARKGRAY, 0.7f));
        DrawText("Cambiar fondo", (int)button.x + 8, (int)button.y + 10, 12, WHITE);

        DrawTextureEx(sprite, pos2, rot2, scale2, tint);

        Vector2 drawPos = { pos.x, pos.y + drawOffsetY };
        DrawTextureEx(sprite, drawPos, rotation, scale, tint);

        DrawText(TextFormat("Pos: (%.1f, %.1f)", pos.x, pos.y), 20, 20, 18, texto);
        DrawText(TextFormat("Salto: %s", isJumping ? "SI" : "NO"), 20, 44, 16, texto);
        DrawText("Flechas: mover  | Espacio: saltar  | R: reiniciar  | M: mostrar/ocultar mensaje", 20, 410, 12, Fade(texto, 0.9f));

        if (showMessage)
        {
            DrawRectangle(100, 80, 600, 120, Fade(BLACK, 0.6f));
            DrawText("EEEEEEH, que atrevido!", 120, 100, 20, RAYWHITE);
            DrawText("Ya que estas aca, ¿como estas? ", 120, 140, 18, RAYWHITE);
        }

        EndDrawing();
    }

    UnloadSound(jumpSnd);
    UnloadTexture(sprite);
    CloseAudioDevice();
    CloseWindow();
    return 0;
}
