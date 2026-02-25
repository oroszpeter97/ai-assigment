#pragma once

#include "model/Chromosome.hpp"
#include "model/Population.hpp"
#include "mutators/IMutator.hpp"
#include "recombinators/IRecombinator.hpp"
#include "fitness_evaluators/IFitnessEvaluator.hpp"
#include "selectors/ISelector.hpp"
#include "metrics_analizers/IMetricsAnalizer.hpp"

#include <iostream>

class IGeneticAlgorithm
{
public:
    virtual ~IGeneticAlgorithm() = default;

    virtual Chromosome run(
        Population population, 
        IMutator& mutator, 
        IRecombinator& recombinator, 
        IFitnessEvaluator& fitnessEvaluator, 
        ISelector& selector, 
        size_t generations,
        IMetricsAnalizer& metricsAnalizer) = 0;

    virtual void printGenerationInfo(const Population&) = 0;
};