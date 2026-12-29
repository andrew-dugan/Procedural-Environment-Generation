#pragma once

#include "../lib/graph.h"

#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <string>
#include <cmath>

class aStar
{
private:
    Graph graph;

    double distance = 0;
    std::vector<int> path;
    int nodesProcessed = 0;
    int maxFringe = 0;
    int currentFringe = 0;
    int fill = 0;
    struct SearchNode
    {
        int id;
        double cost;
    };

    struct CompareSearchNodes
    {
        bool operator()(const SearchNode &a, const SearchNode &b) const
        {
            return a.cost > b.cost;
        }
    };

    double heuristic(int currentId, int goalId)
    {
        double xA = graph.getX(currentId);
        double yA = graph.getY(currentId);

        double xB = graph.getX(goalId);
        double yB = graph.getY(goalId);

        double xDistance = xB - xA;
        double yDistance = yB - yA;

        return std::sqrt(
            xDistance * xDistance +
            yDistance * yDistance);
    }

public:
    int importGraph(std::string fileName)
    {
        return graph.parseFile(fileName);
    }
    int importGraph(Graph &g)
    {
        graph = Graph();

        for (int i = 0; i < g.nodeMax; i++)
        {
            Graph::Node *node = g.getNode(i);
            graph.newNode(node->name, node->cords[0], node->cords[1]);
        }

        for (int i = 0; i < g.nodeMax; i++)
        {
            for (const auto &neighbor : g.getNeighbors(i))
            {
                if (i < neighbor.first)
                    graph.addEdge(i, neighbor.first, neighbor.second);
            }
        }

        return graph.nodeMax;
    }
    double search(int startId, int goalId)
    {
        path.clear();
        distance = 0;

        int nodeCount = graph.nodeMax;

        if (startId < 0 || startId >= nodeCount || goalId < 0 || goalId >= nodeCount)
        {
            return false;
        }

        std::vector<double> gScore(
            nodeCount,
            std::numeric_limits<double>::infinity());

        std::vector<int> parent(nodeCount, -1);

        std::priority_queue<SearchNode, std::vector<SearchNode>, CompareSearchNodes> open;

        gScore[startId] = 0;

        open.push({startId, heuristic(startId, goalId)});
        currentFringe++;
        maxFringe++;
        while (!open.empty())
        {
            SearchNode current = open.top();
            open.pop();
            currentFringe--;
            nodesProcessed++;
            if (current.id == goalId)
            {
                distance = gScore[goalId];

                int currentId = goalId;

                while (currentId != -1)
                {
                    path.push_back(currentId);
                    currentId = parent[currentId];
                }

                std::reverse(path.begin(), path.end());
                fill = nodesProcessed - path.size();

                return distance;
            }

            std::vector<std::pair<int, double>> neighbors =
                graph.getNeighbors(current.id);

            for (const auto &neighbor : neighbors)
            {
                int nextId = neighbor.first;
                double weight = neighbor.second;

                double newDistance =
                    gScore[current.id] + weight;

                if (newDistance < gScore[nextId])
                {
                    gScore[nextId] = newDistance;
                    parent[nextId] = current.id;

                    double estimatedCost =
                        newDistance +
                        heuristic(nextId, goalId);

                    open.push({nextId, estimatedCost});
                    currentFringe++;
                    if (currentFringe > maxFringe)
                    {
                        maxFringe = currentFringe;
                    }
                }
            }
        }

        return -1;
    }

    std::vector<int> getPath() const
    {
        return path;
    }

    double getDistance()
    {
        return distance;
    }
    int getFill()
    {
        return fill;
    }
    int getMaxFringe()
    {
        return maxFringe;
    }
};