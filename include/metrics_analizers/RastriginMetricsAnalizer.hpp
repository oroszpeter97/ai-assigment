#pragma once

#include "recombinators/IRecombinator.hpp"
#include "model/Population.hpp"
#include "fitness_evaluators/IFitnessEvaluator.hpp"
#include "selectors/ISelector.hpp"
#include "recombinators/MultipointCrossoverRecombinator.hpp"

class RastriginMetricsAnalizer {
public:
    RastriginMetricsAnalizer() = default;

    void cleanup();
    void addGenerationData(Population population, IFitnessEvaluator& fitnessEvaluator, ISelector& selector, size_t numOfGenerations, IRecombinator& recombinator);
    void exportMetrics(const std::string& filename);
    void reset() {
        _genNumbers.clear();
        _populationSizes.clear();
        _bestFitnessValues.clear();
        _averageFitnessValues.clear();
        _worstFitnessValues.clear();
        _fitnessEvaluators.clear();
        _selectors.clear();
        _recombinators.clear();
        _recombinationCount = 0;
    }

private:
    size_t _recombinationCount;
    std::vector<size_t> _genNumbers;
    std::vector<size_t> _generationCounts;
    std::vector<double> _populationSizes;
    std::vector<double> _bestFitnessValues;
    std::vector<double> _averageFitnessValues;
    std::vector<double> _worstFitnessValues;
    std::vector<IFitnessEvaluator*> _fitnessEvaluators;
    std::vector<ISelector*> _selectors;
    std::vector<IRecombinator*> _recombinators;
};