#pragma once

typedef struct {
    float x, y;
    float angle;
    float fov;
} Player;

void UpdatePlayer(Player *player);
