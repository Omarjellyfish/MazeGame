#pragma once
#ifndef MAZEGENERATOR_H
#define MAZEGENERATOR_H

#include <vector>
#include <iostream>
#include <algorithm>
#include <random>
#include <stack>
#include <utility>
using namespace std;

const int EMPTY = 0;
const int WALL = 1;
const int START = 2;
const int END = 3;

const int DX[] = { 0, 0, 2, -2 };
const int DY[] = { 2, -2, 0, 0 };

class MazeGenerator {
private:
    int n, m;
    vector<vector<int>> maze;
    mt19937 rng;

    int startX, startY;
    int endX, endY;

public:
    MazeGenerator(int n, int m) : n(n), m(m), rng(random_device{}()) {
        maze = vector<vector<int>>(n, vector<int>(m, WALL));
        generateRandomStartEnd();
        dfsIterative(startX, startY);

        maze[startX][startY] = EMPTY;
        maze[endX][endY] = EMPTY;
    }

    vector<vector<int>> getMaze() { return maze; }

    pair<int, int> getStart() const { return { startX, startY }; }
    pair<int, int> getEnd() const { return { endX, endY }; }

private:
    void generateRandomStartEnd() {
        std::random_device rd;
        std::mt19937 gen(rd());

        std::uniform_int_distribution<> wallDist(0, 3);          // which wall (0=top,1=bottom,2=left,3=right)
        std::uniform_int_distribution<> distX(1, n - 2);         // interior width (except corners)
        std::uniform_int_distribution<> distY(1, m - 2);         // interior height (except corners)

        startX = 1;
        startY = 1;

        int wall = wallDist(gen);

        switch (wall) {
        case 0: // top wall
            endX = distX(gen);
            endY = 0;
            break;

        case 1: // bottom wall
            endX = distX(gen);
            endY = m - 1;
            break;

        case 2: // left wall
            endX = 0;
            endY = distY(gen);
            break;

        case 3: // right wall
            endX = n - 1;
            endY = distY(gen);
            break;
        }


        maze[startX][startY] = EMPTY;
        maze[endX][endY] = EMPTY;
    }


    void dfsIterative(int sx, int sy) {
        stack<pair<int, int>> stk;
        stk.push({ sx, sy });

        maze[sy][sx] = EMPTY;

        while (!stk.empty()) {
            auto [x, y] = stk.top();

            // generate shuffled directions
            vector<int> dirs = { 0, 1, 2, 3 };
            shuffle(dirs.begin(), dirs.end(), rng);

            bool carved = false;

            for (int d : dirs) {
                int nx = x + DX[d];
                int ny = y + DY[d];

                // bounds check
                if (nx < 0 || nx >= m || ny < 0 || ny >= n)
                    continue;

                if (maze[ny][nx] != WALL)
                    continue;

                // carve path
                maze[y + DY[d] / 2][x + DX[d] / 2] = EMPTY;
                maze[ny][nx] = EMPTY;

                stk.push({ nx, ny });
                carved = true;
                break;
            }

            // if no path carved → backtrack
            if (!carved) {
                stk.pop();
            }
        }
    }
};

#endif // MAZEGENERATOR_H
