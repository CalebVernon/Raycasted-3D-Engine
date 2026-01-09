#include "engine.h"
#include "map.h"
#include "raylib.h"
#include <math.h>
#include <stdlib.h>

#define BLOCK_SIZE 64.0f
#define MAX_DIST 2000.0f

void Render3D(Player *player, Texture2D wallTex, Image floorImg, Image ceilImg, int screenWidth, int screenHeight) {
    // 1. Initialize Pixel Buffer and Screen Texture
    static Color *pixels = NULL;
    if (pixels == NULL) pixels = (Color *)malloc(screenWidth * screenHeight * sizeof(Color));
    
    static Texture2D screenTex = { 0 };
    if (screenTex.id == 0) {
        Image img = { pixels, screenWidth, screenHeight, 1, PIXELFORMAT_UNCOMPRESSED_R8G8B8A8 };
        screenTex = LoadTextureFromImage(img);
    }

    // planeDist is the focal length; essential for syncing walls and floor movement
    float planeDist = (screenWidth / 2.0f) / tanf(player->fov / 2.0f);

    // --- 2. FLOOR AND CEILING (Scanline Rendering) ---
    for (int y = 0; y < screenHeight; y++) {
        float p = y - screenHeight / 2.0f;
        if (p == 0) continue; // Skip horizon

        bool isFloor = y > screenHeight / 2;
        
        // Distance from player to the horizontal line on the ground/ceiling
        float rowDistance = (BLOCK_SIZE / 2.0f) * planeDist / fabsf(p);

        // Vectors representing the leftmost and rightmost rays of the FOV
        float rayDirX0 = cosf(player->angle - player->fov / 2.0f);
        float rayDirY0 = sinf(player->angle - player->fov / 2.0f);
        float rayDirX1 = cosf(player->angle + player->fov / 2.0f);
        float rayDirY1 = sinf(player->angle + player->fov / 2.0f);

        // Calculate world-space step per screen pixel
        float floorStepX = rowDistance * (rayDirX1 - rayDirX0) / screenWidth;
        float floorStepY = rowDistance * (rayDirY1 - rayDirY0) / screenWidth;
        
        // World-space start position for this scanline
        float floorX = player->x + rowDistance * rayDirX0;
        float floorY = player->y + rowDistance * rayDirY0;

        for (int x = 0; x < screenWidth; x++) {
            // NORMALIZATION FIX: Scale world coords to 0.0-1.0 relative to BLOCK_SIZE
            float normX = fmodf(floorX, BLOCK_SIZE) / BLOCK_SIZE;
            float normY = fmodf(floorY, BLOCK_SIZE) / BLOCK_SIZE;
            
            // Handle negative coordinates to prevent texture flipping at world origin
            if (normX < 0) normX += 1.0f;
            if (normY < 0) normY += 1.0f;

            int tx = (int)(normX * floorImg.width) % floorImg.width;
            int ty = (int)(normY * floorImg.height) % floorImg.height;

            float br = fmaxf(0.2f, 1.0f - (rowDistance / MAX_DIST));
            Color c = isFloor ? GetImageColor(floorImg, tx, ty) : GetImageColor(ceilImg, tx, ty);
            
            pixels[y * screenWidth + x] = (Color){ (unsigned char)(c.r * br), (unsigned char)(c.g * br), (unsigned char)(c.b * br), 255 };

            floorX += floorStepX;
            floorY += floorStepY;
        }
    }

    UpdateTexture(screenTex, pixels);
    DrawTexture(screenTex, 0, 0, WHITE);

    // --- 3. WALLS (DDA Raycasting) ---
    for (int x = 0; x < screenWidth; x++) {
        float rayAngle = (player->angle - player->fov / 2.0f) + ((float)x / (float)screenWidth) * player->fov;
        float rayDirX = cosf(rayAngle);
        float rayDirY = sinf(rayAngle);

        int mapX = (int)(player->x / BLOCK_SIZE);
        int mapY = (int)(player->y / BLOCK_SIZE);

        float deltaDistX = fabsf(1.0f / rayDirX);
        float deltaDistY = fabsf(1.0f / rayDirY);

        int stepX, stepY;
        float sideDistX, sideDistY;

        if (rayDirX < 0) {
            stepX = -1;
            sideDistX = (player->x / BLOCK_SIZE - mapX) * deltaDistX;
        } else {
            stepX = 1;
            sideDistX = (mapX + 1.0f - player->x / BLOCK_SIZE) * deltaDistX;
        }
        
        if (rayDirY < 0) {
            stepY = -1;
            sideDistY = (player->y / BLOCK_SIZE - mapY) * deltaDistY;
        } else {
            stepY = 1;
            sideDistY = (mapY + 1.0f - player->y / BLOCK_SIZE) * deltaDistY;
        }

        int side = 0; // 0 for X-side, 1 for Y-side
        float wallDist = 0;
        bool hit = false;

        while (wallDist < MAX_DIST / BLOCK_SIZE) {
            if (sideDistX < sideDistY) {
                sideDistX += deltaDistX;
                mapX += stepX;
                side = 0;
            } else {
                sideDistY += deltaDistY;
                mapY += stepY;
                side = 1;
            }
            if (IsWall(mapX, mapY)) { hit = true; break; }
        }

        if (hit) {
            if (side == 0) wallDist = (sideDistX - deltaDistX);
            else           wallDist = (sideDistY - deltaDistY);
            
            float realDist = wallDist * BLOCK_SIZE;
            float corrDist = realDist * cosf(rayAngle - player->angle);

            int wallHeight = (int)((BLOCK_SIZE / corrDist) * planeDist);
            int drawStart = screenHeight / 2 - wallHeight / 2;

            // Texture U calculation (same normalization as floor)
            float hitPos = (side == 0) ? (player->y + realDist * rayDirY) : (player->x + realDist * rayDirX);
            float uNorm = fmodf(hitPos, BLOCK_SIZE) / BLOCK_SIZE;
            if (uNorm < 0) uNorm += 1.0f;

            Rectangle src = { uNorm * wallTex.width, 0, 1, (float)wallTex.height };
            Rectangle dst = { (float)x, (float)drawStart, 1, (float)wallHeight };
            
            float br = fmaxf(0.0f, 1.0f - (realDist / MAX_DIST));
            if (side == 1) br *= 0.7f; // Add shading to Y-facing walls

            DrawTexturePro(wallTex, src, dst, (Vector2){0,0}, 0.0f, (Color){ (unsigned char)(255*br), (unsigned char)(255*br), (unsigned char)(255*br), 255 });
        }
    }

    // Adjust FOV with keyboard
    if (IsKeyDown(KEY_KP_ADD) || IsKeyDown(KEY_EQUAL)) { // numpad + or regular +
        player->fov += 0.01f; // tweak speed to your liking
        if (player->fov > 3.14f) player->fov = 3.14f; // clamp max ~180 degrees
    }

    if (IsKeyDown(KEY_KP_SUBTRACT) || IsKeyDown(KEY_MINUS)) { // numpad - or regular -
        player->fov -= 0.01f;
        if (player->fov < 0.1f) player->fov = 0.1f; // clamp min ~5-6 degrees
    }

}