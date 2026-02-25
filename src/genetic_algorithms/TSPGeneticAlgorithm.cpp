#include "genetic_algorithms/TSPGeneticAlgorithm.hpp"

#include <iostream>

TSPChromosome TSPGeneticAlgorithm::run(
    TSPPopulation population, 
    size_t generations,
    TSPFitnessEvaluator& fitnessEvaluator,
    TSPSelector& selector, 
    TSPRecombinator& recombinator,  
    TSPMutator& mutator,
    std::vector<City> cities,
    TSPMetricsAnalizer& metricsAnalizer) {

    TSPPopulation initialFitness = fitnessEvaluator.evaluate(population, cities);
    TSPChromosome bestChromosome = initialFitness.chromosomes[0];

    metricsAnalizer.reset();

    // Generations
    for (size_t gen = 0; gen < generations; ++gen) {
        population.generation = gen;

        // Evaluate fitness
        TSPPopulation fitnessEvaluatedPopulation = fitnessEvaluator.evaluate(population, cities);

        // Selection
        TSPPopulation selectedPopulation = selector.select(fitnessEvaluatedPopulation);

        // Recombination
        TSPPopulation recombinedPopulation = recombinator.recombine(selectedPopulation);

        // Mutation
        TSPPopulation mutatedPopulation = mutator.mutate(recombinedPopulation);
        
        // Evaluate fitness again
        TSPPopulation finalEvaluatedPopulation = fitnessEvaluator.evaluate(mutatedPopulation, cities);
        
        // Store best chromosome
        for (const auto& chromosome : finalEvaluatedPopulation.chromosomes) {
            if (chromosome.fitness < bestChromosome.fitness) {
                bestChromosome = chromosome;
            }
        }
        
        population = finalEvaluatedPopulation;

        // Collect metrics data
        metricsAnalizer.addGenerationData(population, generations);
    }

    // Export metrics after all generations
    metricsAnalizer.exportMetrics("tsp_metrics.csv");

    return bestChromosome;
}