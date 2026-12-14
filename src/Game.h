#ifndef GAME_H
#define GAME_H
#include "LIBS.h"

#include "Window.h"
#include "Ball.h"
#include "Player.h"
class Game
{
private:
    Window window;
    std::unique_ptr<Ball> ball;
    Player pl1;
    Player pl2;
    sf::Time timeStep = sf::seconds(1.f / 60.f);
    sf::Texture txt;
    std::shared_ptr<sf::Sprite> field;
public:
    Game();
    ~Game() = default;
    void checkCollision();
    void handleInput();
    void update(sf::Time timeStep);
    void render();
    void runGame();
};

#endif // GAME_H
