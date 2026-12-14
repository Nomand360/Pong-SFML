#ifndef BALL_H
#define BALL_H
#include "LIBS.h"
#include <math.h>

class Ball
{
private:
    const float PI = 3.1415926f;
    std::shared_ptr<sf::CircleShape> ball;
    sf::Texture txt;
    float speed_ball;
    float ball_angle;
    sf::Vector2f direction_ball;
    void createBall();
public:
    Ball();
    ~Ball();
    sf::FloatRect getBounds();
    bool ballOut(sf::Vector2u size);
    void setDirection(float angle);
    void render(sf::RenderWindow &window);
    void update(const sf::Time &deltaTime);
    void checkCollision(sf::Vector2u size);
    void setStartPosition();
    void setStartBallSpeed();
};

#endif // BALL_H
