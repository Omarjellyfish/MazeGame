#pragma once
#ifndef COLLIDER_H
#define COLLIDER_H
#include <SFML\Graphics.hpp>
using namespace std;
using namespace sf;
#include <iostream>


class Collider
{
    RectangleShape* body;

public:
    Collider(RectangleShape* body = nullptr) : body(body)
    {
    }
    // ~Collider();

    void setBody(RectangleShape* body)
    {
        this->body = body;
    }

    void Move(float dx, float dy)
    {
        body->move(dx, dy);
    }
    Vector2f GetPosition() { return body->getPosition(); }
    Vector2f GetHalfSize() { return body->getSize() / 2.0f; }

    bool checkCollision(Collider& other, float push)
    {
        Vector2f otherPos = other.GetPosition();
        Vector2f otherSize = other.GetHalfSize();
        Vector2f thisPos = GetPosition();
        Vector2f thisSize = GetHalfSize();

        float deltaX = otherPos.x - thisPos.x;
        float deltaY = otherPos.y - thisPos.y;

        float intersectX = abs(deltaX) - (otherSize.x + thisSize.x);
        float intersectY = abs(deltaY) - (otherSize.y + thisSize.y);

        if (intersectX < 0.0f && intersectY < 0.0f)
        {
            push = min(max(push, 0.0f), 1.0f);

            if (intersectX > intersectY)
            {
                if (deltaX > 0.0f)
                {
                    Move(intersectX * (1.0f - push), 0.0f);
                    other.Move(-intersectX * push, 0.0f);
                }
                else
                {
                    Move(-intersectX * (1.0f - push), 0.0f);
                    other.Move(intersectX * push, 0.0f);
                }
            }
            else
            {
                if (deltaY > 0.0f)
                {
                    Move(0.0f, intersectY * (1.0f - push));
                    other.Move(0.0f, -intersectY * push);
                }
                else
                {
                    Move(0.0f, -intersectY * (1.0f - push));
                    other.Move(0.0f, intersectY * push);
                }
            }
            return true;
        }

        return false;
    };
};
#endif