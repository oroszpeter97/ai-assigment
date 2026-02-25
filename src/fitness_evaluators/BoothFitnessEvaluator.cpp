#include "fitness_evaluators/BoothFitnessEvaluator.hpp"

Population BoothFitnessEvaluator::evaluate(Population population) {
    Population evaluatedPopulation(population);

    for (auto& chromosome : evaluatedPopulation.chromosomes) {
        double fitnessValue = evaluate(chromosome);
        chromosome.UpdateFitness(fitnessValue);
    }

    return evaluatedPopulation;
}

double BoothFitnessEvaluator::evaluate(const Chromosome& chromosome) {
    return pow(chromosome.GetGenes()[0] + 2 * chromosome.GetGenes()[1] - 7, 2) + pow(2 * chromosome.GetGenes()[0] + chromosome.GetGenes()[1] - 5, 2);
}

