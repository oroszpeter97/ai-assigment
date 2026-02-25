#pragma once

#include "genetic_algorithms/IGeneticAlgorithm.hpp"

class GeneticAlgorithm : public IGeneticAlgorithm
{
public:
    GeneticAlgorithm() = default;
    ~GeneticAlgorithm() override = default;
    Chromosome run(
        Population population, 
        IMutator& mutator, 
        IRecombinator& recombinator, 
        IFitnessEvaluator& fitnessEvaluator, 
        ISelector& selector,
        size_t generations,
        IMetricsAnalizer& metricsAnalizer) override;

    void printGenerationInfo(const Population& population) override ;
};