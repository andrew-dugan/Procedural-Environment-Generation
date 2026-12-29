#pragma once

#include "PositionCalculator.h"

class Cohesion
{

private:
    PositionCalculator positionCalculator;

public:
    float neighborRadius = 32.f;

    SteeringData Cohesion::getSteering(const Kinematic *character, const Kinematic *targets, int numTargets)
    {
        sf::Vector2f averagePosition = {};
        int neighborCount = 0;

        for (int i = 0; i < numTargets; i++)
        {
            if (&targets[i] == character)
            {
                continue;
            }

            sf::Vector2f direction = targets[i].position - character->position;
            float distance = direction.length();

            if (distance < neighborRadius)
            {
                averagePosition += targets[i].position;
                neighborCount++;
            }
        }

        if (neighborCount == 0)
        {
            return {};
        }

        averagePosition /= static_cast<float>(neighborCount);

        Kinematic goal = {};
        goal.position = averagePosition;

        return positionCalculator.calculateAcceleration(*character, goal);
    }
};