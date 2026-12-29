#include "../lib/Env.h"
#include "../lib/aStar.h"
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
class Generator
{
public:
    Env &env;
    aStar &a;
    sf::Vector2i *patrolPoints;
    int pSize;
    Generator(Env &e, aStar &aStarObj, sf::Vector2i patrolPoint[], int pSize) : env(e), a(aStarObj), patrolPoints(patrolPoint), pSize(pSize)
    {
    }
    bool validate()
    {
        int startNode = toNode(10, 10);
        int endNode = toNode(90, 90);
        sf::Vector2i home = {500, 500};
        for (int i = 0; i < pSize; i++)
        {
            sf::Vector2i n = patrolPoints[i];

            if (a.search(startNode, toNode(n.x / env.cSize, n.y / env.cSize)) == -1.0)
                return false;
        }
        if (a.search(endNode, toNode(home.x / env.cSize, home.y / env.cSize)) == -1.0 || a.search(startNode, endNode) == -1.0)
        {
            return false;
        }

        return true;
    }
    int gen(int obN)
    {

        int i = 0;
        do
        {

            i++;
            env.g = Graph();
            env.objects.clear();
            for (int i = 0; i < env.xSize; i++)
            {
                for (int y = 0; y < env.ySize; y++)
                {
                    env.g.newNode("", i, y);
                }
            }
            for (int i = 0; i < env.xSize; i++)
            {
                for (int y = 0; y < env.ySize; y++)
                {
                    int id = i * env.ySize + y;
                    if (y + 1 < env.ySize)
                        env.g.addEdge(id, id + 1, 1);

                    if (i + 1 < env.xSize)
                        env.g.addEdge(id, id + env.ySize, 1);

                    if (i + 1 < env.xSize && y + 1 < env.ySize)
                        env.g.addEdge(id, id + env.ySize + 1, std::sqrt(2.0));

                    if (i + 1 < env.xSize && y > 0)
                        env.g.addEdge(id, id + env.ySize - 1, std::sqrt(2.0));
                }
            }
            std::random_device rd;
            std::mt19937 gen(rd());
            std::uniform_int_distribution<int> dist(1, 99);
            std::uniform_int_distribution<int> distS(1, 20);
            for (int i = 0; i < obN; i++)
            {
                env.addRectangle(env.objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
            }
            a.importGraph(env.g);

        } while (!validate());
        return i;
    }
};