#ifndef GAMEMANAGER_H
#define GAMEMANAGER_H


#include <SFML/Graphics.hpp>
#include <vector>
#include "Player.h"
#include "Walls.h"
#include "Treasure.h"

using namespace sf;
using namespace std;

class GameManager
{
private:
    static constexpr float MOVE_SPEED = 2.f;

    Player& player;
    vector<Walls>& walls;
    Treasure& treasure;
    vector<vector<int>> mazeGrid;
    int rowFactor;
    int colFactor;
    bool win;
    bool winScreenShown;

public:
    GameManager(Player& p, vector<Walls>& w, Treasure& t, vector <vector<int>>maze, int rf, int cf)
        : player(p), walls(w), treasure(t), win(false), winScreenShown(false)
    {
        this->mazeGrid = maze;
        this->rowFactor = rf;
        this->colFactor = cf;
    }

    void update()
    {
        if (!win)
        {
            // Wall collision
            for (auto& wall : walls)
            {
                player.getCollider().checkCollision(wall.getCollider(), 0.0f);


            }
            // Treasure collision
            if (player.getCollider().checkCollision(treasure.getCollider(), 0.0f))
            {
                win = true;
                cout << win;
                cout << "\nhello";
            }
            // Handle input

            if (Keyboard::isKeyPressed(Keyboard::W)) {
                player.move(0.0f, -MOVE_SPEED);
                if (mazeGrid[player.getBody().getPosition().x / rowFactor][player.getBody().getPosition().y / colFactor] == 0) {
                    player.move(0.0f, MOVE_SPEED);
                }
            }

            if (Keyboard::isKeyPressed(Keyboard::S)) {
                player.move(0.0f, MOVE_SPEED);
                if (mazeGrid[player.getBody().getPosition().x / rowFactor][player.getBody().getPosition().y / colFactor] == 0) {
                    player.move(0.0f, -MOVE_SPEED);
                }
            }
            if (Keyboard::isKeyPressed(Keyboard::A)) {
                player.move(-MOVE_SPEED, 0.0f);
                if (mazeGrid[player.getBody().getPosition().x / rowFactor][player.getBody().getPosition().y / colFactor] == 0) {
                    player.move(MOVE_SPEED, 0.0f);
                }
            }
            if (Keyboard::isKeyPressed(Keyboard::D)) {
                player.move(MOVE_SPEED, 0.0f);
                if (mazeGrid[player.getBody().getPosition().x / rowFactor][player.getBody().getPosition().y / colFactor] == 0) {
                    player.move(-MOVE_SPEED, 0.0f);
                }
            }


        }
    }

    bool isWin() const { return win; }
    bool hasWinScreenBeenShown() const { return winScreenShown; }
    void setWinScreenShown() { winScreenShown = true; }
};
#endif