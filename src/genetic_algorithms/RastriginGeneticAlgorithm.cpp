#include "genetic_algorithms/RastriginGeneticAlgorithm.hpp"

Chromosome RastriginGeneticAlgorithm::run(
    Population population, 
    IMutator& mutator, 
    IRecombinator& recombinator, 
    IFitnessEvaluator& fitnessEvaluator, 
    ISelector& selector, 
    size_t generations,
    RastriginMetricsAnalizer& metricsAnalizer) {
        
    metricsAnalizer.reset();

    Population initialFitness = fitnessEvaluator.evaluate(population);
    Chromosome bestChromosome = initialFitness.chromosomes[0];

    // Generations
    for (size_t gen = 0; gen < generations; ++gen) {
        population.generation = gen;

        // Evaluate fitness ✅
        Population fitnessEvaluatedPopulation = fitnessEvaluator.evaluate(population);

        // Selection ✅
        Population selectedPopulation = selector.select(fitnessEvaluatedPopulation);

        // Recombination ✅
        Population recombinedPopulation = recombinator.recombine(selectedPopulation);

        // Mutation ✅
        Population mutatedPopulation = mutator.mutate(recombinedPopulation);
        
        // Evaluate fitness again ✅
        Population finalEvaluatedPopulation = fitnessEvaluator.evaluate(mutatedPopulation);
        
        // Store best chromosome ✅
        for (const auto& chromosome : finalEvaluatedPopulation.chromosomes) {
            if (chromosome.GetFitness() < bestChromosome.GetFitness()) {
                bestChromosome = chromosome;
            }
        }

        population.DeepCopy(finalEvaluatedPopulation);

        // Collect metrics data
        metricsAnalizer.addGenerationData(population, fitnessEvaluator, selector, generations, recombinator);
    }

    // Export metrics after all generations
    metricsAnalizer.exportMetrics("metrics.csv");
    
    // Return best chromosome
    return bestChromosome;
}

void RastriginGeneticAlgorithm::printGenerationInfo(const Population& population) {
    std::cout << "Generation " << population.generation << " Info:" << std::endl;
    for (size_t i = 0; i < population.size; ++i) {
        std::cout << "Chromosome " << i << ": " << population.chromosomes[i].ToString() << std::endl;
    }
}