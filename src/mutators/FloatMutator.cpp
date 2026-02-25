#include "mutators/FloatMutator.hpp"

Population FloatMutator::mutate(Population population) {
    Population mutatedPopulation(population);

    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(-maxStep, maxStep);

    for (auto& chromosome : mutatedPopulation.chromosomes) {
        for (size_t i = 0; i < chromosome.GetGeneCount(); ++i) {
            double mutation = dis(gen);
            double newGeneValue = chromosome.GetGene(i) + mutation;
            chromosome.SetGene(i, newGeneValue);
        }
    }

    return mutatedPopulation;
}