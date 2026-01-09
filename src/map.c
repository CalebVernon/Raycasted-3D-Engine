#include "raylib.h"
#include "map.h"
#include <stdlib.h>

static Image mapImage;
static Color *pixels;
static int mapWidth, mapHeight;

void LoadMap(const char *filename) {
    mapImage = LoadImage(filename);
    mapWidth = mapImage.width;
    mapHeight = mapImage.height;
    pixels = LoadImageColors(mapImage); 
}

// New function to find the red pixel
Vector2 GetPlayerSpawn() {
    for (int y = 0; y < mapHeight; y++) {
        for (int x = 0; x < mapWidth; x++) {
            Color c = pixels[y * mapWidth + x];
            // Look for pure Red (255, 0, 0)
            if (c.r == 255 && c.g == 0 && c.b == 0) {
                return (Vector2){ (float)x * 64.0f + 32.0f, (float)y * 64.0f + 32.0f };
            }
        }
    }
    // Default if no red pixel is found
    return (Vector2){ 128.0f, 128.0f }; 
}

int IsWall(int x, int y) {
    if (x < 0 || y < 0 || x >= mapWidth || y >= mapHeight) return 1;

    Color c = pixels[y * mapWidth + x];
    
    // If it's BLACK (wall) or RED (spawn point), it's technically NOT a wall
    // A spawn point should be walkable ground.
    if (c.r == 0 && c.g == 0 && c.b == 0) return 1; // Black is wall
    
    return 0; // Everything else (White/Red) is air
}
// In src/map.c
void FreeMap(void) 
{
    UnloadImage(mapImage);
    if (pixels != NULL) {
        UnloadImageColors(pixels);
    }
}