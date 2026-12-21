#pragma once

#include "VelocityCalculator.h"

class Alignment
{

private:
    VelocityCalculator velocityCalculator;

public:
    float neighborRadius = 32.f;

    SteeringData getSteering(const Kinematic *character, const Kinematic *targets, int numTargets)
    {
        sf::Vector2f averageVelocity = {};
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
                averageVelocity += targets[i].velocity;
                neighborCount++;
            }
        }

        if (neighborCount == 0)
        {
            return {};
        }

        averageVelocity /= static_cast<float>(neighborCount);

        Kinematic goal = {};
        goal.velocity = averageVelocity;

        return velocityCalculator.calculateAcceleration(*character, goal);
    }
};