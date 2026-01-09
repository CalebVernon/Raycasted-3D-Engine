#include "player.h"
#include "map.h"
#include "raylib.h"
#include <math.h>

#define BLOCK_SIZE 64.0f

void UpdatePlayer(Player *p)
{
    float speed = 4.0f;
    float rotSpeed = 0.003f; // Sensitivity for the mouse

    // --- 1. MOUSE ROTATION ---
    // Hide the cursor and lock it to the window (call this once in main or here)
    if (!IsCursorHidden()) DisableCursor();

    // Get how much the mouse moved since the last frame
    Vector2 mouseDelta = GetMouseDelta();
    p->angle += mouseDelta.x * rotSpeed;

    // --- 2. WASD MOVEMENT ---
    float moveX = 0;
    float moveY = 0;

    // Forward/Backward
    if (IsKeyDown(KEY_W)) {
        moveX += cosf(p->angle);
        moveY += sinf(p->angle);
    }
    if (IsKeyDown(KEY_S)) {
        moveX -= cosf(p->angle);
        moveY -= sinf(p->angle);
    }

    // Left/Right Strafing (Perpendicular to the angle)
    if (IsKeyDown(KEY_A)) {
        moveX += cosf(p->angle - PI/2.0f);
        moveY += sinf(p->angle - PI/2.0f);
    }
    if (IsKeyDown(KEY_D)) {
        moveX += cosf(p->angle + PI/2.0f);
        moveY += sinf(p->angle + PI/2.0f);
    }

    // Apply movement with collision detection
    if (moveX != 0 || moveY != 0) {
        // Normalize vector so diagonal movement isn't faster
        float length = sqrtf(moveX * moveX + moveY * moveY);
        moveX = (moveX / length) * speed;
        moveY = (moveY / length) * speed;

        float nextX = p->x + moveX;
        float nextY = p->y + moveY;

        // Basic sliding collision: check X and Y separately
        if (!IsWall((int)(nextX / BLOCK_SIZE), (int)(p->y / BLOCK_SIZE))) {
            p->x = nextX;
        }
        if (!IsWall((int)(p->x / BLOCK_SIZE), (int)(nextY / BLOCK_SIZE))) {
            p->y = nextY;
        }
    }

    // Toggle cursor back if Escape is pressed (to allow closing the window)
    if (IsKeyPressed(KEY_ESCAPE)) {
        if (IsCursorHidden()) EnableCursor();
        else DisableCursor();
    }
}