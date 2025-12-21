#pragma once
#ifndef PLAYER_H
#define PLAYER_H
#include "Collider.h"

class Player
{
    Collider playerCollider;
    Sprite playerSprite;
    RectangleShape body;

public:
    Player(RectangleShape& body, Sprite sprite)
        : body(body), playerSprite(sprite), playerCollider(&this->body) {}

    Collider& getCollider() { return playerCollider; }
    Sprite& getSprite() { return playerSprite; }
    RectangleShape& getBody() { return body; }

    void move(float dx, float dy)
    {
        playerCollider.Move(dx, dy);
        body.move(Vector2f(dx, dy));
        playerSprite.setPosition(playerCollider.GetPosition());
    }
};
#endif