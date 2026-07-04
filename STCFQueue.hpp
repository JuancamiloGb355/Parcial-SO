#pragma once
#include "SJFQueue.hpp"

/* 

Aquí se define el comportamiento de la cola que va utilizar el algoritmo Shortest Time to completion first: aquellos procesos que tienen menos
tiempo restante de ejecución se ejecutan primero
Esta clase hereda de la clase abstracta SchedulingQueue, lo que permite definir polimórficamente el comportamiento para 
distintos algoritmos




*/
class STCFQueue : public SJFQueue {
public:
    explicit STCFQueue(int level_) : SJFQueue(level_) {}

    bool isPreemptive() const override { return true; }
};
