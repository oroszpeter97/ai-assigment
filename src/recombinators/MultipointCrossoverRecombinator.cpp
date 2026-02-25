#include "recombinators/MultipointCrossoverRecombinator.hpp"

Population MultipointCrossoverRecombinator::recombine(Population population) {
    Population newPopulation(population);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_int_distribution<> dis(0, population.chromosomes.size() - 1);

    for (size_t i = 0; i < population.size; i++) {
        Chromosome parent1 = getParentBasedOnProbability(population);
        Chromosome parent2 = getParentBasedOnProbability(population);

        Chromosome offspring = recombine(parent1, parent2);

        newPopulation.chromosomes.push_back(offspring);
    }

    return newPopulation;
}

Chromosome MultipointCrossoverRecombinator::recombine(const Chromosome& parent1, const Chromosome& parent2) {
    if (parent1.GetGeneCount() != parent2.GetGeneCount()) throw std::invalid_argument("Parents must have the same gene count for crossover.");

    size_t geneCount = parent1.GetGeneCount();
    std::vector<size_t> crossoverPoints;
    double interval = static_cast<double>(geneCount) / (_pointCount + 1);
    for (size_t i = 1; i <= _pointCount; ++i) {
        crossoverPoints.push_back(static_cast<size_t>(i * interval));
    }
    std::sort(crossoverPoints.begin(), crossoverPoints.end());

    Chromosome offspring = parent1;
    bool takeFromParent1 = true;
    size_t currentPointIndex = 0;

    for (size_t i = 0; i < geneCount; ++i) {
        if (currentPointIndex < crossoverPoints.size() && i == crossoverPoints[currentPointIndex]) {
            takeFromParent1 = !takeFromParent1;
            ++currentPointIndex;
        }
        if (!takeFromParent1) {
            offspring.SetGene(i, parent2.GetGene(i));
        }
    }

    return offspring;
}


Chromosome MultipointCrossoverRecombinator::getParentBasedOnProbability(Population& population) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    double randValue = dis(gen);
    double cumulativeProbability = 0.0;

    for (const auto& chromosome : population.chromosomes) {
        cumulativeProbability += chromosome.GetSelectionProbability();
        if (randValue <= cumulativeProbability) {
            return chromosome;
        }
    }

    return population.chromosomes.back();
}