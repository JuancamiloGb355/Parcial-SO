#pragma once
#include <deque>
#include <memory>
#include "Process.hpp"

// Clase abstracta para definir los tipos de colas

class SchedulingQueue {
public:
    int level;  
    std::deque<std::shared_ptr<Process>> items;

    explicit SchedulingQueue(int level_) : level(level_) {}
    virtual ~SchedulingQueue() = default;

    void add(std::shared_ptr<Process> p) { items.push_back(std::move(p)); }
    bool isEmpty() const { return items.empty(); }

    // Elige y saca de la cola el próximo proceso a ejecutar.
    virtual std::shared_ptr<Process> popNext() = 0;

    // Qué hacer con un proceso que no terminó (fin de quantum o expropiación).
    virtual void requeue(std::shared_ptr<Process> p) = 0;

    // Solo las colas RR tienen quantum; el resto corre hasta terminar o
    // hasta ser expropiado por una cola de mayor prioridad.
    virtual bool hasQuantum() const { return false; }
    virtual int quantum() const { return 0; }

    // true en colas donde un proceso puede ser interrumpido a media
    // ejecución por OTRO proceso de la MISMA cola (ej. STCF). false en
    // colas no apropiativas dentro de su propio nivel (SJF, Priority) o
    // que se auto-interrumpen por su propio mecanismo (RR vía quantum).
    virtual bool isPreemptive() const { return false; }
};
