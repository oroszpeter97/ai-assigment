#include "recombinators/UniformRecombinator.hpp"

Population UniformRecombinator::recombine(Population population) {
    Population recombinedPopulation(population);
    
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    for (size_t i = 0; i + 1 < recombinedPopulation.size; i += 2) {
        Chromosome parent1 = getParentBasedOnProbability(population);
        Chromosome parent2 = getParentBasedOnProbability(population);

        Chromosome child1 = parent1;
        Chromosome child2 = parent2;
        for (size_t geneIndex = 0; geneIndex < parent1.GetGeneCount(); ++geneIndex) {
            if (dis(gen) < _swapProbability) {
                double tempGene = child1.GetGene(geneIndex);
                child1.SetGene(geneIndex, child2.GetGene(geneIndex));
                child2.SetGene(geneIndex, tempGene);
            }
        }

        recombinedPopulation.chromosomes[i] = child1;
        recombinedPopulation.chromosomes[i + 1] = child2;
    }
    
    return recombinedPopulation;
}

Chromosome UniformRecombinator::getParentBasedOnProbability(Population& population) {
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