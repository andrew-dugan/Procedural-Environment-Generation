#pragma once

#include "SteeringBehavior.h"

class OrientationCalculator : public SteeringBehavior
{
public:
    float maxAngularAcceleration = 1000;
    float maxRotation = 180;
    float targetRadius = 5;

    float slowRadius = 10;

    float timeToTarget = 0.1;
    SteeringData calculateAcceleration(Kinematic character, Kinematic goal)
    {
        SteeringData result = {};

        sf::Angle rotation = goal.orientation - character.orientation;
        float targetRotation;

        rotation = (rotation.wrapSigned());
        float rotationSize = abs(rotation.asDegrees());

        if (rotationSize < targetRadius)
        {
            result.angular = -character.rotation / timeToTarget;
            result.linear = {};
            return result;
        }

        if (rotationSize > slowRadius)
        {
            targetRotation = maxRotation;
        }
        else
        {
            targetRotation = maxRotation * rotationSize / slowRadius;
        }

        targetRotation *= rotation.asDegrees() / rotationSize;

        result.angular = targetRotation - character.rotation;
        result.angular /= timeToTarget;

        float angularAcceleration = abs(result.angular);

        if (angularAcceleration > maxAngularAcceleration)
        {
            result.angular /= angularAcceleration;
            result.angular *= maxAngularAcceleration;
        }

        result.linear = {};
        return result;
    }
};
