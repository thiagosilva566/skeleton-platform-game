#pragma once

#include "raylib/raylib.h"

#include "Types.h"

Player *createPlayer( float x, float y, float width, float height, Color color );
void destroyPlayer( Player *player );
void updatePlayer( Player *player, float delta , GameWorld *gw );
void drawPlayer( Player *player );