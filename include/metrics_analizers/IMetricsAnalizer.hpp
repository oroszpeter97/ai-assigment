#pragma once

#include <vector>

#include "Population.hpp"
#include "fitness_evaluators/IFitnessEvaluator.hpp"
#include "selectors/ISelector.hpp"

class IMetricsAnalizer
{
public:
    virtual void cleanup() = 0;
    virtual void addGenerationData(Population population, IFitnessEvaluator& fitnessEvaluator, ISelector& selector, size_t numOfGenerations) = 0;
    virtual void exportMetrics(const std::string& filename) = 0;
    virtual void reset() {
        _genNumbers.clear();
        _populationSizes.clear();
        _bestFitnessValues.clear();
        _averageFitnessValues.clear();
        _worstFitnessValues.clear();
        _fitnessEvaluators.clear();
        _selectors.clear();
    }

protected:
    std::vector<size_t> _genNumbers;
    std::vector<size_t> _generationCounts;
    std::vector<double> _populationSizes;
    std::vector<double> _bestFitnessValues;
    std::vector<double> _averageFitnessValues;
    std::vector<double> _worstFitnessValues;
    std::vector<IFitnessEvaluator*> _fitnessEvaluators;
    std::vector<ISelector*> _selectors;
};