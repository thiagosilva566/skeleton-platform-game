#pragma once

#include "raylib/raygui.h"

typedef struct Player {
    Rectangle hitbox;
    Color color;
    Vector2 velocity;
} Player;

typedef struct GameWorld {
    Player *player;
    Rectangle ground;
    float gravity;
} GameWorld;