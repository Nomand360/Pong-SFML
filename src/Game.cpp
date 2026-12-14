#include "Game.h"

Game::Game() : window(sf::Vector2u(800, 400), "Tenis SFML"), pl1(sf::Vector2f(0.f, 0.f)), pl2(sf::Vector2f(790.f, 0.f))
{
    srand(time(nullptr));
    ball = std::make_unique<Ball>();
    auto res = txt.loadFromFile("res/PongFieldHorizontal.png", false, sf::IntRect({0,0}, {800, 400}));
    if (res) {
        field = std::make_shared<sf::Sprite>(txt);
    }
    runGame();
}

void Game::checkCollision()
{
    if(pl1.getTopOfPaddie().findIntersection(ball->getBounds()).has_value()){
        ball->setDirection(-static_cast<float>(rand() % 20 + 35));
    }else if(pl1.getBottomOfPaddie().findIntersection(ball->getBounds()).has_value()){
        ball->setDirection(static_cast<float>(rand() % 20 + 35));
    }else if(pl1.getMiddleOfPaddie().findIntersection(ball->getBounds()).has_value()){
        ball->setDirection(static_cast<float>(rand()% 30 - 15));
    }

    if(pl2.getTopOfPaddie().findIntersection(ball->getBounds()).has_value()){
        ball->setDirection(-static_cast<float>(rand() % 20 + 125));
    }else if(pl2.getBottomOfPaddie().findIntersection(ball->getBounds()).has_value()){
        ball->setDirection(static_cast<float>(rand() % 20 + 125));
    }else if(pl2.getMiddleOfPaddie().findIntersection(ball->getBounds()).has_value()){
        ball->setDirection(static_cast<float>(rand()% 30 + 165));
    }
}

void Game::handleInput()
{
    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::W)){
        pl1.setDirection(Direction::Up);
    }else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::S)){
        pl1.setDirection(Direction::Down);
    }else{
        pl1.setDirection(Direction::None);
    }

    if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Up)){
        pl2.setDirection(Direction::Up); 
    }else if(sf::Keyboard::isKeyPressed(sf::Keyboard::Key::Down)){
        pl2.setDirection(Direction::Down);
    }else{
        pl2.setDirection(Direction::None);
    }
}

void Game::update(sf::Time timeStep)
{
    ball->update(timeStep);
    ball->checkCollision(window.getWindowSize());

    handleInput();
    pl1.update(timeStep, window.getWindowSize());
    pl2.update(timeStep, window.getWindowSize());
    checkCollision();

    if(ball->ballOut(window.getWindowSize())){
        ball->setStartPosition();
        ball->setStartBallSpeed();
    }

}

void Game::render()
{
    window.beginDraw();
    window.draw(*field);
    ball->render(*window.getRenderWindow());
    pl1.render(*window.getRenderWindow());
    pl2.render(*window.getRenderWindow());
    window.endDraw();
}

void Game::runGame()
{
    sf::Clock clock;
    sf::Time elapseTime = sf::Time::Zero;
    while(window.getRenderWindow()->isOpen()){
        window.update();
        elapseTime += clock.restart();
        while(elapseTime > timeStep){
            elapseTime -= timeStep;
            update(timeStep);
        }

        render();
    }
}
