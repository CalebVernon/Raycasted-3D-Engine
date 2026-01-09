#include "raylib.h"
#include "engine.h"
#include "player.h"
#include "map.h"

int main(void)
{
    const int screenWidth = 800;
    const int screenHeight = 450;

    InitWindow(screenWidth, screenHeight, "Raycasted 3D Engine");

    // WALL stays as a Texture (GPU)
    Texture2D wallTex = LoadTexture("assets/wall.png");
    SetTextureFilter(wallTex, TEXTURE_FILTER_POINT);

    // FLOOR and CEILING must be Images (CPU)
    // Use LoadImage instead of LoadTexture
    Image floorImg = LoadImage("assets/floor.png");
    Image ceilImg  = LoadImage("assets/ceiling.png");

    LoadMap("assets/map.png");

    Vector2 spawn = GetPlayerSpawn();
    Player player = { spawn.x, spawn.y, 0.0f, 60.0f * DEG2RAD };
    
    SetTargetFPS(60);

    while (!WindowShouldClose())
    {
        UpdatePlayer(&player);

        BeginDrawing();
        ClearBackground(BLACK);

        // Pass the Image variables here
        Render3D(&player, wallTex, floorImg, ceilImg, screenWidth, screenHeight);
        
        DrawFPS(10, 10);
        EndDrawing();
    }

    // Clean up
    UnloadTexture(wallTex);
    UnloadImage(floorImg); // Use UnloadImage for Images
    UnloadImage(ceilImg);

    FreeMap();
    CloseWindow();
    return 0;
}