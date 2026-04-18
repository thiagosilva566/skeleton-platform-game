#include <stdlib.h>

#include "raylib.h"

#include "Player.h"

static void resolverColisaoJogadorCenarioX( Player *player );
static void resolverColisaoJogadorCenarioY( Player *player, float chaoY );

Player *createPlayer( float x, float y, float width, float height, Color color ) {

    Player *player = (Player*) malloc( sizeof( Player ) );

    player->hitbox.x = x;
    player->hitbox.y = y;
    player->hitbox.width = width;
    player->hitbox.height = height;

    player->velocity.x = 0;
    player->velocity.y = 0;

    player->color = color;

    return player;

}

void destroyPlayer( Player *player ) {
    if ( player == NULL ) return;
    free( player );
}

void updatePlayer( Player *player, float delta, GameWorld *gw ) {

    if ( IsKeyDown( KEY_RIGHT ) ) {
        player->velocity.x = 200;
    } else if ( IsKeyDown( KEY_LEFT ) ) {
        player->velocity.x = -200;
    } else {
        player->velocity.x = 0;
    }
    
    player->velocity.y += gw->gravity * delta;

    player->hitbox.x += player->velocity.x * delta;
    player->hitbox.y += player->velocity.y * delta;

    resolverColisaoJogadorCenarioX( player );
    resolverColisaoJogadorCenarioY( player, gw->ground.y );

}

void drawPlayer( Player *player ) {

    DrawRectangleRec( player->hitbox, player->color );

}

static void resolverColisaoJogadorCenarioX( Player *player ) {

    if ( player->hitbox.x + player->hitbox.width > GetScreenWidth() ) {
        player->hitbox.x = GetScreenWidth() - player->hitbox.width;

    } else if ( player->hitbox.x < 0 ) {
        player->hitbox.x = 0;
    }

}

static void resolverColisaoJogadorCenarioY( Player *player, float chaoY ) {

    if ( player->hitbox.y + player->hitbox.height > chaoY ) {
        player->hitbox.y = chaoY - player->hitbox.height;
        player->velocity.y = 0;
    }

}