#pragma once

#include "model/Chromosome.hpp"
#include "model/TSPPopulation.hpp"
#include "fitness_evaluators/TSPFitnessEvaluator.hpp"
#include "selectors/TSPSelector.hpp"
#include "recombinators/TSPRecombinator.hpp"
#include "mutators/TSPMutator.hpp"
#include "metrics_analizers/TSPMetricsAnalizer.hpp"

class TSPGeneticAlgorithm {
public:
    TSPChromosome run(
        TSPPopulation population, 
        size_t generations,
        TSPFitnessEvaluator& fitnessEvaluator,
        TSPSelector& selector, 
        TSPRecombinator& recombinator,  
        TSPMutator& mutator,
        std::vector<City> cities,
        TSPMetricsAnalizer& metricsAnalizer);

    void printGenerationInfo(const TSPPopulation& population);
};