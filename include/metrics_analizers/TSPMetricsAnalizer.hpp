#pragma once

#include <vector>
#include <string>
#include <fstream>
#include <iostream>
#include "model/TSPPopulation.hpp"

class TSPMetricsAnalizer
{
public:
    std::vector<size_t> _genNumbers;
    std::vector<size_t> _generationCounts;
    std::vector<double> _populationSizes;
    std::vector<double> _bestFitnessValues;
    std::vector<double> _averageFitnessValues;
    std::vector<double> _worstFitnessValues;

    void cleanup() {
        std::string folderName = "tsp_metrics";
        std::system(("rm -rf " + folderName).c_str());
    }
    void addGenerationData(TSPPopulation population, size_t numOfGenerations);
    void exportMetrics(const std::string& filename);
    void reset() {
        _genNumbers.clear();
        _populationSizes.clear();
        _bestFitnessValues.clear();
        _averageFitnessValues.clear();
        _worstFitnessValues.clear();
    }
};