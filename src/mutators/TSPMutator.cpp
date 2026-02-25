#include "TSPMutator.hpp"

TSPPopulation TSPMutator::mutate(TSPPopulation population) {
    TSPPopulation mutatedPopulation = population;

    // Mutation: Always at least one swap mutation, then continue with 50% chance until a mutation fails
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    for (auto& chromosome : mutatedPopulation.chromosomes) {
        size_t cityCount = chromosome.cities.size();
        do {
            // Select two distinct positions to swap
            std::uniform_int_distribution<> disIndex(0, cityCount - 1);
            size_t i = disIndex(gen);
            size_t swapIndex = disIndex(gen);
            while (swapIndex == i && cityCount > 1) {
                swapIndex = disIndex(gen);
            }
            std::swap(chromosome.cities[i], chromosome.cities[swapIndex]);
        } while (dis(gen) < 0.5); // Continue mutating with 50% chance
    }

    return mutatedPopulation;
}