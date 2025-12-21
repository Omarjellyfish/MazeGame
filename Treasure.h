#pragma once
#include "Collider.h"
#include <iostream>
#ifndef TREASURE_H
#define TREASURE_H
#include <SFML/Graphics.hpp>
using namespace sf;
using namespace std;


class Treasure {
	Collider treasureCollider;
	RectangleShape body;
	Sprite treasureSprite;
public:
	Treasure(RectangleShape& body, Sprite sprite)
		: body(body),treasureSprite(sprite), treasureCollider(&this->body) {}
	Sprite& getSprite() { return treasureSprite; }
	Collider& getCollider()
	{
		return treasureCollider;
	}
	RectangleShape& getBody()
	{
		return body;
	}
};

#endif