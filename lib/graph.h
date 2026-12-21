#ifndef GRAPH_H
#define GRAPH_H

#include <fstream>
#include <sstream>
#include <string>
#include <memory>
#include <vector>
#include <set>
#include <utility>

class Graph
{
public:
    class Node;

    struct Edge
    {
        Node *nextNode;
        int nextNodeId;
        double weight;
    };

    struct CompareEdges
    {
        bool operator()(const Edge &a, const Edge &b) const
        {
            if (a.weight == b.weight)
            {
                return a.nextNodeId < b.nextNodeId;
            }

            return a.weight < b.weight;
        }
    };

    class Node
    {
    public:
        int id;
        std::string name;
        std::vector<double> cords;
        std::multiset<Edge, CompareEdges> edges;

        Node(int id, std::string name, double x, double y)
        {
            this->id = id;
            this->name = name;

            cords.push_back(x);
            cords.push_back(y);
        }
    };

    std::vector<std::unique_ptr<Node>> nodes;
    int nodeMax = 0;
    int nodeCount = 10000;
    Node *getNode(int id)
    {

        return nodes[id].get();
    }
    bool newNode(std::string name, double x, double y)
    {
        nodes.push_back(
            std::make_unique<Node>(nodeMax, name, x, y));

        nodeMax++;

        return true;
    }
    bool removeEdge(int sourceId, int targetId)
    {
        if (sourceId < 0 || targetId < 0 || sourceId >= nodeMax || targetId >= nodeMax)
        {
            return false;
        }

        bool removed = false;

        auto &sourceEdges = getNode(sourceId)->edges;

        for (auto it = sourceEdges.begin(); it != sourceEdges.end();)
        {
            if (it->nextNodeId == targetId)
            {
                it = sourceEdges.erase(it);
                removed = true;
            }
            else
            {
                ++it;
            }
        }

        auto &targetEdges = getNode(targetId)->edges;
        for (auto it = targetEdges.begin(); it != targetEdges.end(); ++it)
        {
            if (it->nextNodeId == sourceId)
            {
                targetEdges.erase(it);
                removed = true;
                break;
            }
        }

        return removed;
    }
    bool removeNode(int nodeId)
    {
        Node *node = getNode(nodeId);
        if (node == nullptr)
            return false;

        while (!node->edges.empty())
        {
            int neighborId = node->edges.begin()->nextNodeId;
            if (!removeEdge(nodeId, neighborId))
                return false;
        }
        nodeCount--;
        return true;
    }
    int getnodeMax()
    {
        return nodeMax;
    }

    double getX(int nodeId)
    {
        return getNode(nodeId)->cords[0];
    }

    double getY(int nodeId)
    {
        return getNode(nodeId)->cords[1];
    }

    std::vector<std::pair<int, double>> getNeighbors(int nodeId)
    {
        std::vector<std::pair<int, double>> neighbors;

        for (const Edge &edge : getNode(nodeId)->edges)
        {
            neighbors.push_back({edge.nextNodeId, edge.weight});
        }

        return neighbors;
    }

    bool addEdge(int sourceId, int targetId, double weight)
    {
        if (sourceId < 0 || targetId < 0 ||
            sourceId >= nodeMax || targetId >= nodeMax)
        {
            return false;
        }

        getNode(sourceId)->edges.insert(
            Edge{getNode(targetId), targetId, weight});

        getNode(targetId)->edges.insert(
            Edge{getNode(sourceId), sourceId, weight});

        return true;
    }

    int parseFile(const std::string &fileName)
    {
        std::ifstream file(fileName);

        if (!file.is_open())
        {

            return false;
        }

        std::string line;

        while (std::getline(file, line))
        {
            std::stringstream ss(line);

            std::string name;
            double x;
            double y;
            char colon;

            std::getline(ss, name, '\t');

            ss >> x >> colon >> y;

            if (colon != ':')
            {
                return 0;
            }

            newNode(name, x, y);
        }

        file.close();

        file.open(fileName);

        if (!file.is_open())
        {
            return 0;
        }

        int i = 0;

        // Read edges
        while (std::getline(file, line))
        {
            std::string burn;
            int nextNodeId;
            double weight;
            char colon;
            char comma;

            std::stringstream ss(line);

            std::getline(ss, burn, '\t');

            std::getline(ss, burn, '\t');

            while (ss >> nextNodeId >> colon >> weight)
            {
                if (colon != ':')
                {
                    return false;
                }

                // File already contains both directions
                if (i < nextNodeId)
                {
                    if (!addEdge(i, nextNodeId, weight))
                    {
                        return false;
                    }
                }

                if (!(ss >> comma))
                {
                    break;
                }

                if (comma != ',')
                {
                    return false;
                }
            }

            i++;
        }

        return this->getnodeMax();
    }
};

#endif