#pragma once

#include "SteeringBehavior.h"

class VelocityCalculator : public SteeringBehavior
{

public:
    float maxAcceleration;
    float timeToTarget = 0.1f;

    SteeringData calculateAcceleration(Kinematic character, Kinematic goal)
    {
        SteeringData result{};
        if (timeToTarget > 0)
        {
            result.linear = (goal.velocity - character.velocity) / timeToTarget;

            if (result.linear.length() > maxAcceleration)
            {
                result.linear = result.linear.normalized() * maxAcceleration;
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
