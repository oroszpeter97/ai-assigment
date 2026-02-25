#pragma once

#include "model/Chromosome.hpp"
#include "model/Population.hpp"
#include "mutators/IMutator.hpp"
#include "recombinators/IRecombinator.hpp"
#include "fitness_evaluators/IFitnessEvaluator.hpp"
#include "selectors/ISelector.hpp"
#include "metrics_analizers/RastriginMetricsAnalizer.hpp"

#include <iostream>

class RastriginGeneticAlgorithm
{
public:
    RastriginGeneticAlgorithm() = default;
    ~RastriginGeneticAlgorithm()  = default;
    Chromosome run(
        Population population, 
        IMutator& mutator, 
        IRecombinator& recombinator, 
        IFitnessEvaluator& fitnessEvaluator, 
        ISelector& selector,
        size_t generations,
        RastriginMetricsAnalizer& metricsAnalizer);

    void printGenerationInfo(const Population& population);
};