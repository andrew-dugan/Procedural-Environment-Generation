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
    aStar a2;
    aStar a3;
    aStar a4;

    int i1 = 0;
    int i2 = 0;
    int objN = 24;

    PositionCalculator postionCalc;
    PositionCalculator postionCalc2;

    postionCalc.slowRadius = 0;
    postionCalc.goalRadius = 5;

    postionCalc2.slowRadius = 0;
    postionCalc2.goalRadius = 5;
    postionCalc2.maxSpeed = 50;

    OrientationCalculator orientationCalc;
    orientationCalc.slowRadius = 5;
    orientationCalc.maxRotation = 180;
    orientationCalc.timeToTarget = 0.05 / 2;

    // env.initialize();

    sf::Clock wClock;
    sf::Clock hClock;

    Kinematic spriteK = {};
    Kinematic spriteKh = {};

    sf::CircleShape dot(3.f);
    dot.setFillColor(sf::Color::Red);
    dot.setOrigin({3.f, 3.f});

    sf::CircleShape gdot(3.f);
    gdot.setFillColor(sf::Color::Green);
    gdot.setOrigin({3.f, 3.f});

    unsigned int windowWidth = 1000;
    unsigned int windowHeight = 1000;

    sf::Texture texture;

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<int> dist(0, 1);
    int random = dist(gen);

    if (!texture.loadFromFile("boid-sm.png"))
    {
        return 1;
    }

    sf::Sprite hunter(texture);
    hunter.setColor(sf::Color::Blue);
    hunter.setOrigin({texture.getSize().x / 2.f, texture.getSize().y / 2.f});

    sf::Sprite runner(texture);
    runner.setOrigin({texture.getSize().x / 2.f, texture.getSize().y / 2.f});
    runner.setPosition({900, 900});

    Seek seek(env, a, postionCalc, orientationCalc, hunter, spriteKh);
    Seek patrol(env, a2, postionCalc, orientationCalc, hunter, spriteKh);
    Seek flee(env, a4, postionCalc2, orientationCalc, runner, spriteK);

    patrol.hunting = false;
    bool chasing = false;

    sf::Vector2i target = {(int)runner.getPosition().x, (int)runner.getPosition().y};
    sf::Vector2i targetCopy = target;
    seek.target = &targetCopy;

    bool returningHome = false;
    sf::Vector2i home = {500, 500};

    sf::Vector2i patrolPoints[6] = {
        {120, 130},
        //{550, 80},
        {880, 110},
        //{870, 300},
        {690, 480},
        //{910, 890},
        {450, 940},
        // {120, 890},
        {120, 510},
        //{450, 500},
        {510, 270}};

    patrol.target = &patrolPoints[0];
    hunter.setPosition({100.f, 100.f});
    Generator envgen(env, a2, patrolPoints, 6);
    envgen.gen(objN);
    a.importGraph(env.g);
    a2.importGraph(env.g);
    a3.importGraph(env.g);
    a4.importGraph(env.g);
    sf::RenderWindow window(sf::VideoMode({windowWidth, windowHeight}), "title");
    window.setPosition({100, 100});
    window.clear(sf::Color::White);
    window.setFramerateLimit(60);

    std::queue<sf::CircleShape> breadcrumbs;

    const int MAX_BREADCRUMBS = postionCalc.maxSpeed / 10;
    int i = postionCalc.maxSpeed / 10;
    int j = 0;
    int k = 0;
    bool sightLine = false;

    BTSelector root;

    // Eating behavior
    auto &eat = root.add<BTSequence>();

    eat.add<BTCondition>([&]()
                         { return (hunter.getPosition() - runner.getPosition()).length() < 15.f; });

    eat.add<BTAction>([&]()
                      {
                          hunter.setPosition({100.f, 100.f});
                          runner.setPosition({900.f, 900.f});

                          spriteKh = {};
                          spriteK = {};
                          chasing = false;
                          returningHome=false;


                          seek.path.clear();
                          patrol.path.clear();
                          flee.path.clear();
                          seek.i = 30;
                          patrol.i = 30;
                          flee.i=30;
                          seek.pathKUninitialized = true;
                          patrol.pathKUninitialized = true;
                          flee.pathKUninitialized=true;
                          j = 0;
                          k = 0;
                          patrol.target = &patrolPoints[k];

                          hClock.restart();
                          wClock.restart();
    sf::Vector2f hunterv = hunter.getPosition();
    sf::Vector2f runnerv = runner.getPosition();
    int x = static_cast<int>(std::round(hunterv.x / env.cSize));
    int y = static_cast<int>(std::round(hunterv.y / env.cSize));
    int startNode = toNode(x, y);

    x = static_cast<int>(std::round(runnerv.x / env.cSize));
    y = static_cast<int>(std::round(runnerv.y / env.cSize));
    int endNode = toNode(x, y);
    envgen.gen(objN);
    a.importGraph(env.g);
    a2.importGraph(env.g);
    a3.importGraph(env.g);
    a4.importGraph(env.g);
    return 1; });

    // Chase behavior
    auto &chase = root.add<BTSequence>();

    auto &chaseSel = chase.add<BTSelector>();
    auto &chaseSeq = chaseSel.add<BTSequence>();

    chaseSeq.add<BTCondition>([&]()
                              { return sightLine; });

    chaseSeq.add<BTAction>([&]()
                           {
                               targetCopy = target;
                               chasing = true;
                               return 1; });

    chaseSel.add<BTCondition>([&]()
                              { return chasing; });

    auto &hunt = chase.add<BTSequence>();
    hunt.add<BTCondition>([&]()
                          { return chasing; });
    hunt.add<BTAction>([&]()
                       {
                           hClock.restart();


                           if (seek.seek())
                           {
                               return 0;
                           }
                           chasing = false;
                           return -1; });

    // Random movement behavior
    auto &movement = root.add<BTRandomSelector>();

    movement.add<BTAction>([&]()
                           {
                               hClock.restart();

                               if ((hunter.getPosition() - sf::Vector2f((float)patrol.target->x, (float)patrol.target->y)).length() < 15.f)
                               {
                                   if (++k > 10)
                                       k = 0;
                                   patrol.target = &patrolPoints[k];
                                   while(!patrol.seek()){
                                    if (++k > 10)
                                       k = 0;
                                   patrol.target = &patrolPoints[k];
                                   }
                               }

                               if (patrol.seek() && j != 500)
                                   return 0;

                               j = 0;

                               return -1; });

    movement.add<BTAction>([&]()
                           {
                               wander(hunter, hClock, spriteKh, env, i2);


                               if (j != 100)
                                   return 0;
                               else
                                   j = 0;

                               return 1; });

    sf::Vector2f hunterv = hunter.getPosition();
    sf::Vector2f runnerv = runner.getPosition();
    int x = static_cast<int>(std::round(hunterv.x / env.cSize));
    int y = static_cast<int>(std::round(hunterv.y / env.cSize));

    int startNode = toNode(x, y);

    x = static_cast<int>(std::round(runnerv.x / env.cSize));
    y = static_cast<int>(std::round(runnerv.y / env.cSize));
    int endNode = toNode(x, y);

    while (window.isOpen())
    {
        while (const std::optional event = window.pollEvent())
        {
            if (event->is<sf::Event::Closed>())
            {
                window.close();
            }
        }

        target = {(int)runner.getPosition().x, (int)runner.getPosition().y};

        if (i == 10)
        {
            i = 0;

            sf::CircleShape crumb(3.f);
            crumb.setPosition(hunter.getPosition());
            crumb.setFillColor(sf::Color::Black);

            sf::CircleShape crumb2(3.f);
            crumb2.setPosition(runner.getPosition());
            crumb2.setFillColor(sf::Color::Black);

            breadcrumbs.push(crumb);
            breadcrumbs.push(crumb2);
        }

        if (breadcrumbs.size() > MAX_BREADCRUMBS)

        {
            breadcrumbs.pop();
            breadcrumbs.pop();
        }

        i++;

        if (j == 500)
        {
            random = dist(gen);
            j = 0;
            patrol.pathKUninitialized = true;
            seek.pathKUninitialized = true;
            patrol.target = &patrolPoints[k];
        }

        j++;

        hunterv = hunter.getPosition();
        runnerv = runner.getPosition();

        window.clear(sf::Color::White);

        int dx = std::abs((int)(hunterv.x / env.cSize) - (int)(runnerv.x / env.cSize));
        int dy = std::abs((int)(hunterv.y / env.cSize) - (int)(runnerv.y / env.cSize));

        int x = static_cast<int>(std::round(hunterv.x / env.cSize));
        int y = static_cast<int>(std::round(hunterv.y / env.cSize));
        int startNode = toNode(x, y);

        x = static_cast<int>(std::round(runnerv.x / env.cSize));
        y = static_cast<int>(std::round(runnerv.y / env.cSize));
        int endNode = toNode(x, y);

        a3.search(startNode, endNode);

        sightLine = !a3.getPath().empty() &&
                    a3.getDistance() <= std::max(dx, dy) +
                                            (std::sqrt(2.0) - 1.0) * std::min(dx, dy);

        if (sightLine)
        {
            returningHome = false;
            flee.target = &patrolPoints[k];
            flee.seek();
        }
        else
        {
            if (returningHome)
            {

                if ((runner.getPosition() - sf::Vector2f((float)home.x, (float)home.y)).length() < 15.f)
                {
                    returningHome = false;
                }
                else
                {
                    flee.target = &home;
                    returningHome = flee.seek();
                }
            }
            else
            {
                auto oldP = runner.getPosition();
                returningHome = wander(runner, wClock, spriteK, env, i1);
                if (returningHome)
                {
                    runner.setPosition(oldP);
                }
            }
        }

        spriteKh.position = hunter.getPosition();

        root.tick();

        std::queue<sf::CircleShape> temp = breadcrumbs;

        while (!temp.empty())
        {
            window.draw(temp.front());
            temp.pop();
        }

        for (const auto &obj : env.objects)
        {
            window.draw(obj);
        }

        window.draw(hunter);
        window.draw(runner);

        window.display();
    }

    return 0;
};
