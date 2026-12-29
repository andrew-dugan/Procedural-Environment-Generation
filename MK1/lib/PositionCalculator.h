#pragma once

#include "SteeringBehavior.h"

class PositionCalculator : public SteeringBehavior
{

public:
    float goalRadius = 5;
    float slowRadius = 30;
    float timeTogoal = 0.1;
    float maxSpeed = 100;
    SteeringData calculateAcceleration(Kinematic character, Kinematic goal)
    {
        SteeringData result = {};
        sf::Vector2f direction = goal.position - character.position;
        float distance = direction.length();
        float goalSpeed;
        if (distance < goalRadius)
        {
            result.linear = -character.velocity / timeTogoal;
            result.angular = 0;
            return result;
        }
        if (distance > slowRadius)
        {
            goalSpeed = maxSpeed;
        }
        else
        {
            goalSpeed = maxSpeed * distance / slowRadius;
        }
        sf::Vector2f goalVelocity = direction.normalized();
        goalVelocity *= goalSpeed;

        result.linear = goalVelocity - character.velocity;
        result.linear /= timeTogoal;

        result.angular = 0;

        return result;
    }
};
