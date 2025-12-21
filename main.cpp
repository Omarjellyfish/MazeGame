#include <SFML/Graphics.hpp>
#include <vector>
#include <cmath>
#include <iostream>
#include "MazeGenerator.h"
#include "GameManager.h"
#include "Player.h"
#include "Walls.h"
#include "Treasure.h"
using namespace sf;
using namespace std;
const int WINDOW_WIDTH = 800;
const int WINDOW_HEIGHT = 608;
void displayWinScreen(RenderWindow& window)
{
    Font font;
    if (!font.loadFromFile("Assets//a.ttf"))
    {
        cout << "Failed to load font! Make sure arial.ttf is in project directory." << endl;
        return;

    }

    Text winText;
    winText.setFont(font);
    winText.setString("YOU WIN!");
    winText.setCharacterSize(80);
    winText.setFillColor(Color::Yellow);
    winText.setOutlineColor(Color::Black);
    winText.setOutlineThickness(3);

    FloatRect textBounds = winText.getLocalBounds();
    winText.setPosition(
        WINDOW_WIDTH / 2 - textBounds.width / 2,
        WINDOW_HEIGHT / 2 - textBounds.height / 2
    );

    Text instrText;
    instrText.setFont(font);
    instrText.setString("Press ESC to exit");
    instrText.setCharacterSize(30);
    instrText.setFillColor(Color::White);
    FloatRect instrBounds = instrText.getLocalBounds();
    instrText.setPosition(
        WINDOW_WIDTH / 2 - instrBounds.width / 2,
        WINDOW_HEIGHT / 2 + 100
    );
    
    window.clear(Color::Black);
    window.draw(winText);
    window.draw(instrText);
    window.display();
}
float dt = 0;
int windowSizeX = 800;
int windowSizeY = 608;
int CELL_SIZE = 32;
RenderWindow window(VideoMode(windowSizeX, windowSizeY), "Maze Game");

View view = window.getDefaultView();
void CreateNewGame() {

}
int main() {
    window.setFramerateLimit(60);
    RectangleShape playerBody(Vector2f(32, 32));
    playerBody.setFillColor(Color::Red);
    Sprite playerSprite;

    RectangleShape treasureBody(Vector2f(32, 32));
    treasureBody.setFillColor(Color::Yellow);
    Sprite treasureSprite;

    Treasure treasure(treasureBody,treasureSprite);
    Player player(playerBody, playerSprite);

    MazeGenerator mazeGen = MazeGenerator((windowSizeX / CELL_SIZE), (windowSizeY / CELL_SIZE));
    
    vector<vector<int>> maze = mazeGen.getMaze();
    
    vector<Walls> walls;
    Sprite wallSprite;

    for (int y = 0; y < (windowSizeY / CELL_SIZE); y++)
    {
        for (int x = 0; x < (windowSizeX / CELL_SIZE);x++)
        {
            
            if (maze[x][y] == 1) {
                RectangleShape wallBody(Vector2f(CELL_SIZE, CELL_SIZE));
                wallBody.setPosition(x * CELL_SIZE, y * CELL_SIZE);
                
                wallBody.setFillColor(Color::Black);
                Walls* wall= new Walls(wallBody, wallSprite);
                walls.push_back(*wall);

                //printf("pos %.0f %.0f\n", wallBody.getPosition().x, wallBody.getPosition().y);
            }
        }
    }
    for (auto& wall : walls) {
        float x, y;
        x = wall.getCollider().GetPosition().x;
        y = wall.getCollider().GetPosition().y;
        cout << "x: " << x << " y: " << y << endl;
    }
    pair<int, int> start = mazeGen.getStart();
    player.getCollider().Move(start.first * CELL_SIZE, start.second * CELL_SIZE );
    pair<int, int> end = mazeGen.getEnd();
    treasure.getCollider().Move(end.first * CELL_SIZE , end.second * CELL_SIZE);
    
    GameManager gameManager(player, walls, treasure,maze, (windowSizeX / CELL_SIZE), (windowSizeY / CELL_SIZE));
    Clock clock;
    while (window.isOpen()) {
        Event event;

        while (window.pollEvent(event)) {
            if (event.type == Event::Closed)
                window.close();
    
 

        }
        if (Keyboard::isKeyPressed(Keyboard::R)) {
            CreateNewGame();
        }
        if (!gameManager.isWin())
        {
            window.clear(Color::White);
            for (auto& wall : walls)
                window.draw(wall.getBody());
            window.draw(treasure.getBody());

            // Draw player
            window.draw(player.getBody());
            dt = clock.restart().asSeconds();
;
            gameManager.update(dt);




            window.display();
        }
        else
        {
            if (!gameManager.hasWinScreenBeenShown())
                {
            
                   gameManager.setWinScreenShown();
                }

        displayWinScreen(window);

                if (Keyboard::isKeyPressed(Keyboard::Escape))
                    window.close();
            }
        
        }
    return 0;
    }
