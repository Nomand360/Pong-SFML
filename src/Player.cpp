#include "Player.h"
#include <iostream>

void Player::initPlayer(sf::Vector2f pos)
{
    speed = 400.f;
    sf::Vector2f size(10.f, 75.f);

    auto res = txt.loadFromFile("res/PaddingFirst.png", false, sf::IntRect({0,0}, {10, 75}));
    if (res) {
        player = std::make_shared<sf::Sprite>(txt);
        player->setPosition(pos);
    }
    else {
        std::cout << res << std::endl;
    }
    
}

Player::Player(sf::Vector2f pos)
{
   initPlayer(pos);
}

Player::~Player()
{

}

const sf::FloatRect Player::getTopOfPaddie()
{
    return sf::FloatRect({player->getPosition().x, player->getPosition().y}, {player->getGlobalBounds().size.x, 15.f});
}

const sf::FloatRect Player::getMiddleOfPaddie()
{
    return sf::FloatRect({player->getPosition().x, player->getPosition().y + 15.f}, {player->getGlobalBounds().size.x, 45.f});
}

const sf::FloatRect Player::getBottomOfPaddie()
{
    return sf::FloatRect({player->getPosition().x, player->getPosition().y + 60.f}, {player->getGlobalBounds().size.x, 15.f});
}

void Player::checkCollision(sf::Vector2u size)
{
    if(player->getPosition().y <= 0.f && (dir != Direction::Down)){
        setDirection(Direction::None);
    }
    if(player->getPosition().y + player->getGlobalBounds().size.y >= size.y && (dir != Direction::Up)){
        setDirection(Direction::None);
    }
}

void Player::setDirection(Direction d)
{
    dir = d;
}

void Player::move(sf::Time delta)
{
    switch (dir) {
    case Direction::Up:{
        player->move({0, -1.f * (speed * delta.asSeconds())});
        break;
    }
    case Direction::Down:{
        player->move({0, 1.f * (speed * delta.asSeconds())});
        break;
    }
    case Direction::None:{
        player->move({0, 0});
        break;
    }
    }
}

void Player::render(sf::RenderWindow &window)
{
    window.draw(*player);
}

void Player::update(sf::Time deltaTime, sf::Vector2u size)
{
    checkCollision(size);
    move(deltaTime);
}
