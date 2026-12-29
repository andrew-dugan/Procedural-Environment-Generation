#pragma once

#include "../lib/graph.h"

#include <vector>
#include <queue>
#include <limits>
#include <algorithm>
#include <string>

class dijkstra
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

public:
    double importGraph(std::string fileName)
    {
        return graph.parseFile(fileName);
    }

    double search(int startId, int goalId)
    {
        path.clear();
        distance = 0;

        int nodeCount = graph.getNodeCount();

        if (startId < 0 || startId >= nodeCount || goalId < 0 || goalId >= nodeCount)
        {
            return false;
        }

        std::vector<double> distances(
            nodeCount,
            std::numeric_limits<double>::infinity());

        std::vector<int> parent(nodeCount, -1);

        std::priority_queue<SearchNode, std::vector<SearchNode>, CompareSearchNodes> open;

        distances[startId] = 0;
        open.push({startId, 0});
        currentFringe++;
        maxFringe++;
        while (!open.empty())
        {
            SearchNode current = open.top();
            open.pop();
            currentFringe--;
            nodesProcessed++;
            if (current.cost > distances[current.id])
            {
                continue;
            }

            if (current.id == goalId)
            {
                distance = distances[goalId];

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

            std::vector<std::pair<int, double>> neighbors = graph.getNeighbors(current.id);

            for (const auto &neighbor : neighbors)
            {
                int nextId = neighbor.first;
                double weight = neighbor.second;

                double newDistance =
                    distances[current.id] + weight;

                if (newDistance < distances[nextId])
                {
                    distances[nextId] = newDistance;
                    parent[nextId] = current.id;

                    open.push({nextId, newDistance});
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

    std::vector<int> getPath()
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