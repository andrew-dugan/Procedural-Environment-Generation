#pragma once

#include <SFML/Graphics.hpp>
#include <vector>
#include "graph.h"
#include <cmath>
#include <random>

class Env
{
public:
    std::vector<sf::RectangleShape> objects;
    int xSize = 100;
    int ySize = 100;
    int cSize = 10;
    Graph g;
    void addRectangle(std::vector<sf::RectangleShape> &collection, int x, int y, int width, int height, sf::Color color)
    {

        int xL = x - width / 2;
        int xU = xL + width;
        int yL = y - height / 2;
        int yU = yL + height;
        int padding = 1;

        // if (xL < 0 || xU > xSize || yL < 0 || yU > ySize)
        //     return;
        for (int i = xL - padding; i < xU + padding; i++)
        {
            for (int y = yL - padding; y < yU + padding; y++)
            {
                if (i >= 0 && i < xSize && y >= 0 && y < ySize)
                {
                    int id = i * ySize + y;
                    g.removeNode(id);
                }
            }
        }
        sf::RectangleShape rect({width * cSize, height * cSize});

        rect.setPosition({xL * cSize, yL * cSize});
        rect.setFillColor(color);
        collection.push_back(rect);
    }
    void initialize()
    {
        g = Graph();
        objects.clear();
        for (int i = 0; i < xSize; i++)
        {
            for (int y = 0; y < ySize; y++)
            {
                g.newNode("", i, y);
            }
        }
        for (int i = 0; i < xSize; i++)
        {
            for (int y = 0; y < ySize; y++)
            {
                int id = i * ySize + y;
                if (y + 1 < ySize)
                    g.addEdge(id, id + 1, 1);

                if (i + 1 < xSize)
                    g.addEdge(id, id + ySize, 1);

                if (i + 1 < xSize && y + 1 < ySize)
                    g.addEdge(id, id + ySize + 1, std::sqrt(2.0));

                if (i + 1 < xSize && y > 0)
                    g.addEdge(id, id + ySize - 1, std::sqrt(2.0));
            }
        }
        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<int> dist(1, 99);
        std::uniform_int_distribution<int> distS(1, 20);

        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
        addRectangle(objects, dist(gen), dist(gen), distS(gen), distS(gen), sf::Color::Black);
    }
    Graph::Node *getNode(int nodeId)
    {
        return g.getNode(nodeId);
    }
};