#pragma once
#include <vector>
#include <memory>
#include <string>
#include "Process.hpp"

// Lee líneas "etiqueta; BT; AT; Q; Pr", ignorando líneas vacías o con '#'
std::vector<std::shared_ptr<Process>> readProcesses(const std::string& path);

// Escribe "etiqueta; BT; AT; Q; Pr; WT; CT; RT; TAT" + línea de promedios,
// respetando el orden original del archivo de entrada
void writeResults(const std::string& path,
                   const std::vector<std::shared_ptr<Process>>& finished,
                   const std::vector<std::shared_ptr<Process>>& originalOrder);
