#pragma once	
#ifndef MAZECELL_H
#define MAZECELL_H
#include "SFML/Graphics.hpp"
#include <iostream>

using namespace sf;
using namespace std;

class MazeCell
{
	
	RectangleShape& left;
	RectangleShape& right;
	RectangleShape& top;
	RectangleShape& bottom;
	RectangleShape& unvisitedBlock;
	float mazeThicknessX;
	float mazeThicknessY;
	public:
		MazeCell(RectangleShape& left, RectangleShape& right, RectangleShape& top, RectangleShape& bottom, RectangleShape& unvisitedBlock, float mazeThicknessX, float mazeThicknessY)
			: left(left), right(right), top(top), bottom(bottom), unvisitedBlock(unvisitedBlock), mazeThicknessX(mazeThicknessX), mazeThicknessY(mazeThicknessY), isVisited(false) {}
		
		bool isVisited;
		void Visit() {
						isVisited = true;
		}
		void clearLeftWall() {
			left.setFillColor(Color::White);
		}
		void clearRightWall() {
			right.setFillColor(Color::White);
		}
		void clearTopWall() {
			top.setFillColor(Color::White);
		}
		void clearBottomWall() {
			bottom.setFillColor(Color::White);
		}
};
#endif // !MAZECELL_H
