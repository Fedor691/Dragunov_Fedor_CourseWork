#pragma once
#include "Calculator.h"
#include <iosfwd>
#include <vector>

using Results = std::vector<ResultRecord>; // результаты обработки выражений

size_t countErrors(const Results& results, size_t first = 0);
void printResults(std::ostream& out, const Results& results, size_t first = 0);
bool loadFromFile(const std::string& filename, Results& results);
bool saveToFile(const std::string& filename, const Results& results);
std::string getUniqueFilename(const std::string& name);
