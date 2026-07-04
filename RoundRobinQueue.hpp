#pragma once
#include "SchedulingQueue.hpp"

/* 

Aquí se define el comportamiento de la cola que va utilizar el algoritmo Round Robin: un quantum de tiempo especìfico para 
cada proceso dentro de esta cola
Esta clase hereda de la clase abstracta SchedulingQueue, lo que permite definir polimórficamente el comportamiento para distintos algoritmos




*/

class RoundRobinQueue : public SchedulingQueue {
    int q;
public:
    RoundRobinQueue(int level_, int quantum_) : SchedulingQueue(level_), q(quantum_) {}

    std::shared_ptr<Process> popNext() override {
        auto p = items.front();
        items.pop_front();
        return p;
    }

    void requeue(std::shared_ptr<Process> p) override {
        items.push_back(std::move(p));  // vuelve al final (cola circular)
    }

    bool hasQuantum() const override { return true; }
    int quantum() const override { return q; }
};
