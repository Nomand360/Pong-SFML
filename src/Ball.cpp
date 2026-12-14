#include "Ball.h"
#include <iostream>

void Ball::createBall()
{
    setStartBallSpeed();
    ball = std::make_shared<sf::CircleShape>();
    auto res = txt.loadFromFile("res/Ball.png", false, sf::IntRect({0,0}, {10, 10}));
    if (res) {
        ball->setTexture(&txt);
    }
    ball->setRadius(5.f);
    setStartPosition();
}

Ball::Ball()
{
    createBall();
}

Ball::~Ball()
{
}

sf::FloatRect Ball::getBounds()
{
    return ball->getGlobalBounds();
}

bool Ball::ballOut(sf::Vector2u size)
{
    if((ball->getPosition().x + ball->getRadius() * 2 > size.x && (direction_ball.x > 0)) ||
                (ball->getPosition().x < 0 && (direction_ball.x < 0))){
        return true;
        }else{
        return false;
    }
}

void Ball::setDirection(float angle)
{
    direction_ball.x = std::cos(angle * (PI /180));
    direction_ball.y = std::sin(angle * (PI /180));
    speed_ball += 5.f;
}

void Ball::render(sf::RenderWindow &window)
{
    window.draw(*ball);
}

void Ball::update(const sf::Time &deltaTime)
{
    ball->move(direction_ball * (speed_ball * deltaTime.asSeconds()));
}

void Ball::checkCollision(sf::Vector2u size)
{
    if((ball->getPosition().y + ball->getRadius() * 2 > size.y && (direction_ball.y > 0)) ||
            (ball->getPosition().y < 0 && (direction_ball.y < 0))){
        direction_ball.y = -direction_ball.y;
    }
}

void Ball::setStartPosition()
{
    ball->setPosition({400.f + ball->getRadius(), 200.f + ball->getRadius()});
}

void Ball::setStartBallSpeed()
{
    ball_angle = 180.f * (PI / 180);
    speed_ball = 250.f;
    direction_ball = sf::Vector2f(std::cos(ball_angle), std::sin(ball_angle));
}
