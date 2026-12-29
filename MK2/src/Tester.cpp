#include <SFML/Graphics.hpp>

#include "../lib/SteeringBehavior.h"
#include "../lib/PositionCalculator.h"
#include "../lib/OrientationCalculator.h"
#include "../lib/VelocityCalculator.h"
#include "../lib/RotationCalculator.h"
#include "../lib/Tools.h"
#include "../lib/Env.h"
#include "../lib/aStar.h"
#include "../lib/Wander.h"
#include "../lib/Seek.h"
#include "../lib/BehaviorTree.h"
#include "../lib/generator.h"

#include <queue>
int main()
{
    Env env;
    aStar a;
    int objN = 10;
    sf::Vector2i patrolPoints[11] = {
        {120, 130},
        {880, 110},
        {690, 480},
        {450, 940},
        {120, 510},
        {510, 270}};
    int num = 0;
    sf::Clock clock;
    clock.restart();
    Generator envgen(env, a, patrolPoints, 6);

    for (int i = 16; i < 25; i++)
    {

        for (int j = 0; j < 1000; j++)
        {

            sf::Clock clock;

            num = envgen.gen(i);
            double avgObstacleSize = 0;

            for (const auto &obj : env.objects)
            {
                auto size = obj.getSize();
                avgObstacleSize += size.x * size.y;
            }
            double pathLength = a.search(
                toNode(10, 10),
                toNode(90, 90));
            if (!env.objects.empty())
            {
                avgObstacleSize /= env.objects.size();
                avgObstacleSize /= (env.cSize * env.cSize);
            }
            printf("%d  %d  %d %.3f %.3f\n", num, env.g.nodeCount, clock.restart().asMilliseconds(), pathLength, avgObstacleSize);
        }
        printf("%d 50505050\n", i);
    }
}
