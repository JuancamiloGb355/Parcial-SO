#include <iostream>
#include <vector>
#include <memory>
#include <string>
#include "SchedulingQueue.hpp"
#include "RoundRobinQueue.hpp"
#include "SJFQueue.hpp"
#include "STCFQueue.hpp"
#include "PriorityQueueSched.hpp"
#include "MLQScheduler.hpp"
#include "IOUtils.hpp"

std::vector<std::unique_ptr<SchedulingQueue>> buildQueues() {
    
std::vector<std::unique_ptr<SchedulingQueue>> queues;

queues.push_back(std::make_unique<RoundRobinQueue>(1,1));
queues.push_back(std::make_unique<RoundRobinQueue>(2,3));
queues.push_back(std::make_unique<SJFQueue>(3));
   
return queues;
}

int main(int argc, char* argv[]) {
    if (argc != 3 && argc != 4) {
        std::cerr << "Uso: " << argv[0] << " <archivo_entrada> <archivo_salida> [esquema]\n";
        return 1;
    }

    std::string inPath = argv[1];
    std::string outPath = argv[2];
    

    auto processes = readProcesses(inPath);
    auto queues = buildQueues();

    MLQScheduler scheduler(std::move(queues), processes);
    auto finished = scheduler.run();

    writeResults(outPath, finished, processes);
    std::cout << "Listo. Resultados en " << outPath << "\n";
    return 0;
}
