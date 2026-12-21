
#pragma once
#include <functional>
#include <memory>
#include <utility>
#include <vector>
#include <algorithm>
#include <random>
#include <numeric>

class BTNode
{
public:
    virtual ~BTNode() = default;
    virtual int tick() = 0;
};

class BTComposite : public BTNode
{
public:
    std::vector<std::unique_ptr<BTNode>> children;

    template <typename T, typename... Args>
    T &add(Args &&...args)
    {
        auto node = std::make_unique<T>(std::forward<Args>(args)...);
        T &ref = *node;
        children.push_back(std::move(node));
        return ref;
    }
};

class BTSelector : public BTComposite
{
public:
    int tick() override
    {
        for (auto &child : children)
        {
            int result = child->tick();
            if (result != -1)
                return result;
        }
        return -1;
    }
};

class BTSequence : public BTComposite
{
public:
    int tick() override
    {
        for (auto &child : children)
        {
            int result = child->tick();
            if (result != 1)
                return result;
        }
        return 1;
    }
};

class BTCondition : public BTNode
{
public:
    std::function<bool()> condition;

    explicit BTCondition(std::function<bool()> fn) : condition(std::move(fn)) {}

    int tick() override
    {
        if (condition())
        {
            return 1;
        }
        else
        {
            return -1;
        }
    }
};

class BTAction : public BTNode
{
public:
    std::function<int()> action;

    explicit BTAction(std::function<int()> fn) : action(std::move(fn)) {}

    int tick() override
    {
        return action();
    }
};

class BTRandomSelector : public BTComposite
{
public:
    std::mt19937 gen{std::random_device{}()};
    std::vector<int> order;
    int current = 0;

    void reset()
    {
        order.clear();
        current = 0;
    }

    int tick() override
    {
        if (children.empty())
            return -1;

        if (order.empty())
        {
            for (int i = 0; i < children.size(); i++)
                order.push_back(i);

            std::shuffle(order.begin(), order.end(), gen);
        }

        while (current < order.size())
        {
            int result = children[order[current]]->tick();

            if (result == 0)
                return 0;

            if (result == 1)
            {
                reset();
                return 1;
            }

            current++;
        }

        reset();
        return -1;
    }
};
