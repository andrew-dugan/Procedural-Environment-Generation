#include <SFML/Graphics.hpp>

#include "../lib/SteeringBehavior.h"
#include "../lib/PositionCalculator.h"
#include "../lib/OrientationCalculator.h"
#include "../lib/VelocityCalculator.h"
#include "../lib/RotationCalculator.h"
#include "../lib/Tools.h"
#include "../lib/Env.h"
#include "../lib/aStar.h"
#include <queue>
class Seek
{
public:
    Env &env;
    aStar &a;
    PositionCalculator &postionCalc;
    OrientationCalculator &orientationCalc;
    VelocityCalculator volocityCalc;

    sf::Sprite &sprite;
    int endNode = 0;
    int startNode = 0;
    std::vector<int> path;
    Kinematic &spriteK;
    Kinematic pathK = {};
    float tolerance = 10.f;
    int nextId;
    bool pathKUninitialized = true;
    int i = 30;
    sf::Clock clock;
    int State = 0;
    bool hunting = true;
    sf::Vector2i *target;
    Seek(Env &e, aStar &aStarObj, PositionCalculator &p, OrientationCalculator &o, sf::Sprite &s, Kinematic &k)
        : env(e), a(aStarObj), postionCalc(p), orientationCalc(o), sprite(s), spriteK(k)
    {
        postionCalc.timeTogoal = 1;
    }
    int toNode(int x, int y)
    {
        return (x * 100 + y);
    }
    int toX(int id)
    {
        return id / 100;
    }

    int toY(int id)
    {
        return id % 100;
    }

    bool seek()
    {

        if (i == 30)
        {
            if (target == nullptr)
            {
                return false;
            }
            sf::Vector2f current = sprite.getPosition();
            startNode = toNode((int)current.x / env.cSize, (int)current.y / env.cSize);
            endNode = toNode(target->x / env.cSize, target->y / env.cSize);
            a.search(startNode, endNode);

            if (!a.getPath().empty())
            {
                path = a.getPath();
                std::reverse(path.begin(), path.end());
                path.pop_back();
                // sf::CircleShape crumb(3.f);
                // crumb.setPosition(sprite.getPosition());
                // crumb.setFillColor(sf::Color::Black);
            }
            if (path.empty())
            {
                // printf("       %d,%d,%f,(%d)", dx, dy, a.getDistance(), (a.getDistance() <= std::max(dx, dy) + (std::sqrt(2.0) - 1.0) * std::min(dx, dy)));
                i = 0;

                return false;
            }
            i = 0;

            pathKUninitialized = true;

            // breadcrumbs.push(crumb);
        }

        i++;
        spriteK.position = sprite.getPosition();
        spriteK.orientation = sprite.getRotation();

        float deltaTime = clock.restart().asSeconds();
        if (deltaTime > 0.02)
        {
            deltaTime = 0.02;
        }
        if (!path.empty() && (pathKUninitialized || (spriteK.position - pathK.position).length() <= tolerance))
        {
            postionCalc.slowRadius = 0;

            pathKUninitialized = false;
            nextId = path.back();
            path.pop_back();
            pathK.position = {(toX(nextId) + 0.5f) * env.cSize, (toY(nextId) + 0.5f) * env.cSize};
        }
        // if (path.empty() && (spriteK.position - pathK.position).length() > tolerance)
        // {
        //     postionCalc.slowRadius = 5;
        // }
        sf::Vector2f direction = pathK.position - spriteK.position;

        if (direction != sf::Vector2f{})
        {
            pathK.orientation = direction.angle();
        }

        SteeringData direct = postionCalc.calculateAcceleration(spriteK, pathK);
        if (direct.linear != sf::Vector2f{0, 0})
        {
            spriteK.velocity += direct.linear * deltaTime;
        }

        if (spriteK.velocity != sf::Vector2f{0.f, 0.f})
        {
            pathK.orientation = spriteK.velocity.angle();
        }

        SteeringData align = orientationCalc.calculateAcceleration(spriteK, pathK);
        spriteK.rotation += align.angular * deltaTime;

        sprite.move(spriteK.velocity * deltaTime);
        sprite.rotate(sf::degrees(spriteK.rotation * deltaTime));
        return true;
    }
};