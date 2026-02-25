#include "fitness_evaluators/LeviFitnessEvaluator.hpp"

Population LeviFitnessEvaluator::evaluate(Population population) {
    Population evaluatedPopulation(population);

    for (auto& chromosome : evaluatedPopulation.chromosomes) {
        double fitnessValue = evaluate(chromosome);
        chromosome.UpdateFitness(fitnessValue);
    }

    return evaluatedPopulation;
}

double LeviFitnessEvaluator::evaluate(const Chromosome& chromosome) {
    return pow(sin(3 * M_PI * chromosome.GetGenes()[0]) + pow(chromosome.GetGenes()[0] - 1, 2) * (1 + sin(3 * M_PI * chromosome.GetGenes()[1])), 2)
         + pow(sin(2 * M_PI * chromosome.GetGenes()[1]) + pow(chromosome.GetGenes()[1] - 1, 2) * (1 + sin(2 * M_PI * chromosome.GetGenes()[0])), 2);
}
