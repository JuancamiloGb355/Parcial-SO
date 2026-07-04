#pragma once
#include <vector>
#include <memory>
#include <map>
#include "SchedulingQueue.hpp"

// Orquesta N colas con prioridad entre los niveles

//

class MLQScheduler {
public:
    MLQScheduler(std::vector<std::unique_ptr<SchedulingQueue>> queues,
                 std::vector<std::shared_ptr<Process>> allProcesses);

    std::vector<std::shared_ptr<Process>> run();

private:
    std::vector<std::unique_ptr<SchedulingQueue>> queues_;
    std::map<int, SchedulingQueue*> queueByLevel_;

    std::vector<std::shared_ptr<Process>> pending_;   
    std::vector<std::shared_ptr<Process>> finished_;

    int time_ = 0;
    std::shared_ptr<Process> current_;
    SchedulingQueue* currentQueue_ = nullptr;
    int ticksRun_ = 0;

    void releaseArrivals();
    SchedulingQueue* highestPriorityNonEmpty();
    void maybePreempt();
    void maybePreemptWithinLevel();
    void pickNextIfNeeded();
};
