#include "IOUtils.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <iomanip>
#include <map>

static std::string trim(const std::string& s) {
    size_t start = s.find_first_not_of(" \t\r\n");
    size_t end = s.find_last_not_of(" \t\r\n");
    if (start == std::string::npos) return "";
    return s.substr(start, end - start + 1);
}

std::vector<std::shared_ptr<Process>> readProcesses(const std::string& path) {
    std::ifstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("No se pudo abrir el archivo: " + path);
    }

    std::vector<std::shared_ptr<Process>> processes;
    std::string line;

    while (std::getline(file, line)) {
        std::string trimmed = trim(line);
        if (trimmed.empty() || trimmed[0] == '#') continue;

        std::vector<std::string> parts;
        std::stringstream ss(trimmed);
        std::string field;
        while (std::getline(ss, field, ';')) {
            parts.push_back(trim(field));
        }
        if (parts.size() != 5) {
            throw std::runtime_error("Línea con formato inválido: " + line);
        }

        processes.push_back(std::make_shared<Process>(
            parts[0],                 // label
            std::stoi(parts[1]),      // bt
            std::stoi(parts[2]),      // at
            std::stoi(parts[3]),      // queue
            std::stoi(parts[4])       // priority
        ));
    }
    return processes;
}

void writeResults(const std::string& path,
                   const std::vector<std::shared_ptr<Process>>& finished,
                   const std::vector<std::shared_ptr<Process>>& originalOrder) {
    std::ofstream file(path);
    if (!file.is_open()) {
        throw std::runtime_error("No se pudo escribir el archivo: " + path);
    }

    
    std::map<std::string, int> order;
    for (size_t i = 0; i < originalOrder.size(); ++i) {
        order[originalOrder[i]->label] = static_cast<int>(i);
    }

    std::vector<std::shared_ptr<Process>> sorted = finished;
    std::sort(sorted.begin(), sorted.end(),
              [&order](const auto& a, const auto& b) {
                  return order[a->label] < order[b->label];
              });

    file << "# etiqueta; BT; AT; Q; Pr; WT; CT; RT; TAT\n";

    double wtSum = 0, ctSum = 0, rtSum = 0, tatSum = 0;
    int n = static_cast<int>(sorted.size());

    for (const auto& p : sorted) {
        int wt = p->waitingTime();
        int ct = p->finishedAt;
        int rt = p->responseTime();
        int tat = p->turnaroundTime();

        wtSum += wt; ctSum += ct; rtSum += rt; tatSum += tat;

        file << p->label << "; " << p->bt << "; " << p->at << "; "
             << p->queueLevel << "; " << p->priority << "; "
             << wt << "; " << ct << "; " << rt << "; " << tat << "\n";
    }

    file << std::fixed << std::setprecision(1)
         << "# WT=" << (wtSum / n) << "; CT=" << (ctSum / n)
         << "; RT=" << (rtSum / n) << "; TAT=" << (tatSum / n) << ";\n";
}
