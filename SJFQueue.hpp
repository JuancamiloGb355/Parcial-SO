#pragma once
#include <algorithm>
#include "SchedulingQueue.hpp"

/* 

Aquí se define el comportamiento de la cola que va utilizar el algoritmo Shortest Job first: aquellos procesos con menor burst 
time se ejecutan primero.
Esta clase hereda de la clase abstracta SchedulingQueue, lo que permite definir polimórficamente el comportamiento para 
distintos algoritmos




*/
class SJFQueue : public SchedulingQueue {
public:
    explicit SJFQueue(int level_) : SchedulingQueue(level_) {}

    std::shared_ptr<Process> popNext() override {
        auto it = std::min_element(
            items.begin(), items.end(),
            [](const auto& a, const auto& b) { return a->remaining < b->remaining; }
        );
        auto p = *it;
        items.erase(it);
        return p;
    }

    void requeue(std::shared_ptr<Process> p) override {
        // Si fue expropiado antes de terminar, vuelve a competir por
        // remaining time (podría cambiar su turno).
        items.push_back(std::move(p));
    }
};
