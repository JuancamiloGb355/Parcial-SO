#pragma once
#include <string>
/*

Clase que permite definir un proceso y sus atributos: tiempo de llegada, burst time, tiempo restante, nivel de cola en el
que se encuentra, su prioridad, tiempo de respuesta o la primera vez que entra a la CPU y tiempo de finalización o 
completado




*/


class Process {
public:
    std::string label;
    int bt;            
    int remaining;      
    int at;             
    int queueLevel;      
    int priority;       

    int startedAt = -1; 
    int finishedAt = -1;

    Process(std::string label_, int bt_, int at_, int queueLevel_, int priority_)
        : label(std::move(label_)), bt(bt_), remaining(bt_),
          at(at_), queueLevel(queueLevel_), priority(priority_) {}

    int responseTime() const { return startedAt - at; }
    int turnaroundTime() const { return finishedAt - at; }
    int waitingTime() const { return turnaroundTime() - bt; }
};
