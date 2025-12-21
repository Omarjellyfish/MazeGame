#pragma once
#ifndef WALLS_H
#define WALLS_H
#include "Collider.h"
#include <iostream>
#include <SFML/Graphics.hpp>
using namespace sf;
using namespace std;


class Walls
{
	RectangleShape body;
	Collider wallCollider;
	Sprite wallSprite;
public:
	Walls( RectangleShape bodyy, Sprite sprite) : body(bodyy),wallSprite(sprite), wallCollider(&body)
	{
	}

	Sprite& getSprite() { return wallSprite; }
	Collider& getCollider()
	{
		return wallCollider;
	}

	RectangleShape& getBody()
	{
		return body;
	}

};


#endif