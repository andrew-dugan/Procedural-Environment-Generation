#pragma once

#include <SFML/Graphics.hpp>

constexpr unsigned int WINDOW_WIDTH = 1000;
constexpr unsigned int WINDOW_HEIGHT = 1000;
constexpr float PADDING = 5.f;

bool onWall(sf::Sprite &sprite)
{
    // return false;
    sf::Vector2f position = sprite.getPosition();
    sf::Angle ang = sprite.getRotation();
    bool amOnWall = false;

    if (position.x < PADDING)
    {
        amOnWall = true;
        position.x = WINDOW_WIDTH - PADDING;
    }

    if (position.x > WINDOW_WIDTH - PADDING)
    {
        amOnWall = true;
        position.x = PADDING;
    }

    if (position.y < PADDING)
    {
        amOnWall = true;
        position.y = WINDOW_HEIGHT - PADDING;
    }

    if (position.y > WINDOW_HEIGHT - PADDING)
    {
        amOnWall = true;
        position.y = PADDING;
    }
    sprite.setPosition(position);
    sprite.setRotation(ang);
    return amOnWall;
}