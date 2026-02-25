#include "fitness_evaluators/RastriginFitnessEvaluator.hpp"

Population RastriginFitnessEvaluator::evaluate(Population population) {
    Population evaluatedPopulation(population);

    for (auto& chromosome : evaluatedPopulation.chromosomes) {
        double fitnessValue = evaluate(chromosome);
        chromosome.UpdateFitness(fitnessValue);
    }

    return evaluatedPopulation;
}

double RastriginFitnessEvaluator::evaluate(const Chromosome& chromosome) {
    const double A = 10.0;
    double sum = A * chromosome.GetGeneCount();
    for (const auto& xi : chromosome.GetGenes()) {
        sum += (xi * xi - A * cos(2 * M_PI * xi));
    }
    return sum;
}