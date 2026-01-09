#pragma once
#include "raylib.h"
void LoadMap(const char *filename);
void FreeMap();
int IsWall(int x, int y);

int GetMapWidth();
int GetMapHeight();
Vector2 GetPlayerSpawn();