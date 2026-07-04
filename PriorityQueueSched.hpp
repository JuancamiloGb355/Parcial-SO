#pragma once
#include <algorithm>
#include "SchedulingQueue.hpp"

// Nombrada "...Sched" para no chocar con std::priority_queue

class PriorityQueueSched : public SchedulingQueue {
public:
    explicit PriorityQueueSched(int level_) : SchedulingQueue(level_) {}

    std::shared_ptr<Process> popNext() override {
        auto it = std::max_element(
            items.begin(), items.end(),
            [](const auto& a, const auto& b) { return a->priority < b->priority; }
        );
        auto p = *it;
        items.erase(it);
        return p;
    }

    void requeue(std::shared_ptr<Process> p) override {
        items.push_back(std::move(p));
    }
};
