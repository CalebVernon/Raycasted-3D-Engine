#ifndef ENGINE_H
#define ENGINE_H

#include "raylib.h"
#include "player.h"

// Note: Floor and Ceiling now use Image, Walls still use Texture2D
void Render3D(Player *player, Texture2D wallTex, Image floorImg, Image ceilImg, int screenWidth, int screenHeight);

#endif