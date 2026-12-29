#pragma once

#include "SteeringBehavior.h"

class RotationCalculator : public SteeringBehavior
{

public:
    float maxAcceleration;
    float timeToTarget = 0.1f;
    SteeringData calculateAcceleration(Kinematic character, Kinematic goal)
    {
        SteeringData result{};
        if (timeToTarget > 0)
        {
            result.angular =
                (goal.rotation - character.rotation) / timeToTarget;

            if (std::abs(result.angular) > maxAcceleration)
            {
                if (result.angular > 0.f)
                {
                    result.angular = maxAcceleration;
                }
                else
                {
                    result.angular = -maxAcceleration;
                }
            }
        }
        else
        {
            result.angular = 0.f;
            result.linear = {0.f, 0.f};
        }
        return result;
    }
};
