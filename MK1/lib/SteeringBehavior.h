#pragma once

#include <SFML/Graphics.hpp>
struct Kinematic
{
    sf::Vector2f position;
    sf::Angle orientation;

    sf::Vector2f velocity;
    float rotation;
};

struct SteeringData
{
    sf::Vector2f linear;
    float angular;
};

class SteeringBehavior
{
public:
    virtual SteeringData calculateAcceleration(
        Kinematic character,
        Kinematic goal) = 0;

    virtual ~SteeringBehavior() = default;
};