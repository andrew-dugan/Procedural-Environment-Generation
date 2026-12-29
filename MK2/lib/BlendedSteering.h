#pragma once

#include "Separation.h"
#include "Alignment.h"
#include "Cohesion.h"

class BlendedSteering
{
public:
    Separation separation;
    Alignment alignment;
    Cohesion cohesion;

    float separationWeight = 1.f;
    float alignmentWeight = 1.5f;
    float cohesionWeight = 0.5f;
    float maxAcceleration = 3000.f;

    SteeringData getSteering(const Kinematic *character, const Kinematic *targets, int numTargets)
    {
        SteeringData result = {};

        SteeringData separationResult = separation.getSteering(character, targets, numTargets);
        SteeringData alignmentResult = alignment.getSteering(character, targets, numTargets);
        SteeringData cohesionResult = cohesion.getSteering(character, targets, numTargets);
        result.linear = separationResult.linear * separationWeight + alignmentResult.linear * alignmentWeight + cohesionResult.linear * cohesionWeight;
        return result;
    }
};