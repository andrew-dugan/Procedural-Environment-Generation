#pragma once

#include "SteeringBehavior.h"

class Separation
{
public:
    float maxAcceleration = 3000.f;
    float threshold = 16.f;
    float decayCoefficient = 100000.f;

    SteeringData getSteering(const Kinematic *character, const Kinematic *targets, int numTargets)
    {
        SteeringData result = {};

        for (int i = 0; i < numTargets; i++)
        {
            if (&targets[i] == character)
            {
                continue;
            }

            sf::Vector2f direction = character->position - targets[i].position;
            float distance = direction.length();

            if (distance > 0.f && distance < threshold)
            {
                float strength = decayCoefficient / (distance * distance);

                if (strength > maxAcceleration)
                {
                    strength = maxAcceleration;
                }

                direction = direction.normalized();
                result.linear += direction * strength;
            }
        }

        return result;
    }
};