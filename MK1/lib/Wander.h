
#pragma once

#include <SFML/Graphics.hpp>

#include "SteeringBehavior.h"
#include "PositionCalculator.h"
#include "OrientationCalculator.h"
#include "VelocityCalculator.h"
#include "RotationCalculator.h"
#include "Tools.h"
#include "Env.h"

#include <queue>
#include <random>
#include <cmath>

static bool wander(sf::Sprite &sprite, sf::Clock &clock, Kinematic &spriteK, Env &env, int &i)
{
    float maxRotation = 90;
    float speed = 50.f;

    std::random_device rd;
    static std::mt19937 gen(rd());
    std::uniform_real_distribution<float> dist(-90.f, 90.f);

    if (i == 20)
    {
        i = 0;
    }
    i++;

    spriteK.position = sprite.getPosition();
    spriteK.orientation = sprite.getRotation();
    float deltaTime = clock.restart().asSeconds();
    if (deltaTime > 0.02f)
        deltaTime = 0.02f;
    if (i == 5)
    {
        float randomValue = dist(gen);
        int rotationInterval = static_cast<int>((randomValue + 90) / 20);

        switch (rotationInterval)
        {
        case 0:
            spriteK.rotation = -90;
            break;
        case 1:
            spriteK.rotation = -60;
            break;
        case 2:
            spriteK.rotation = -30;
            break;
        case 3:
            spriteK.rotation = 0;
            break;
        case 4:
            spriteK.rotation = 0;
            break;
        case 5:
            spriteK.rotation = 30;
            break;
        case 6:
            spriteK.rotation = 60;
            break;
        case 7:
        case 8:
            spriteK.rotation = 90;
            break;
        default:
            spriteK.rotation = 0;
            break;
        }
    }

    if (spriteK.rotation > maxRotation)
    {
        spriteK.rotation = maxRotation;
    }
    else if (spriteK.rotation < -maxRotation)
    {
        spriteK.rotation = -maxRotation;
    }

    sprite.rotate(sf::degrees(spriteK.rotation * deltaTime));
    bool blocked;
    int p = 0;
    do
    {
        if (p == 360)
        {
            p = 0;
            deltaTime = deltaTime + 0.0001;
        }
        p++;
        spriteK.orientation = spriteK.orientation + sf::degrees(spriteK.rotation * deltaTime);
        spriteK.velocity = sf::Vector2f(speed, spriteK.orientation);

        sf::Vector2f nextPosition = sprite.getPosition() + spriteK.velocity * deltaTime;

        int x = static_cast<int>(std::round(nextPosition.x / env.cSize));
        int y = static_cast<int>(std::round(nextPosition.y / env.cSize));

        blocked = x < 0 || x >= env.xSize || y < 0 || y >= env.ySize;

        if (!blocked)
        {
            int nodeId = x * env.ySize + y;
            Graph::Node *node = env.getNode(nodeId);
            blocked = node == nullptr || node->edges.empty();
        }

        if (blocked)
        {
            sprite.rotate(sf::degrees(1.f));
            spriteK.orientation = sprite.getRotation();
            spriteK.rotation = 0;
        }

    } while (blocked);

    sprite.move(spriteK.velocity * deltaTime);

    // if (onWall(sprite))
    // {
    //     spriteK.position = sprite.getPosition();
    //     return true;
    // }

    return false;
}
