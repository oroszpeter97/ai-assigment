#include "TSPRecombinator.hpp"

#include "TSPRecombinator.hpp"

/*
 * 1. Select two parent chromosomes from the population based on selection probability.
 * 2. Randomly choose two crossover points (startPos, endPos).
 * 3. Copy the segment between the crossover points from Parent 1 to the offspring.
 * 4. Fill the remaining positions in the offspring with cities from Parent 2, preserving their order and skipping duplicates.
 * 5. Repeat for each chromosome in the population to generate new offspring.
 * 6. Return the new population.
 */
TSPPopulation TSPRecombinator::recombine(TSPPopulation population) {
    TSPPopulation newPopulation = population;

    for (size_t i = 0; i < population.size; i++) {
        // 1. Select two parents based on their selection probability
        size_t parent1Index = getParentBasedOnProbability(population);
        size_t parent2Index = getParentBasedOnProbability(population);

        const TSPChromosome& parent1 = population.chromosomes[parent1Index];
        const TSPChromosome& parent2 = population.chromosomes[parent2Index];

        size_t cityCount = parent1.cities.size();
        // 2. Initialize offspring with -1 (unassigned cities)
        std::vector<int> offspringCities(cityCount, -1);

        std::random_device rd;
        std::mt19937 gen(rd());
        std::uniform_int_distribution<> dis(0, cityCount - 1);

        // 3. Randomly select two crossover points
        size_t startPos = dis(gen);
        size_t endPos = dis(gen);

        if (startPos > endPos) std::swap(startPos, endPos);

        // 4. Copy the segment from Parent 1 to the offspring
        for (size_t j = startPos; j <= endPos; ++j) {
            offspringCities[j] = parent1.cities[j];
        }

        // 5. Fill remaining positions with cities from Parent 2, skipping duplicates
        size_t currentPos = (endPos + 1) % cityCount;
        for (size_t j = 0; j < cityCount; ++j) {
            size_t parent2Pos = (endPos + 1 + j) % cityCount;
            int cityToAdd = parent2.cities[parent2Pos];

            if (std::find(offspringCities.begin(), offspringCities.end(), cityToAdd) == offspringCities.end()) {
                offspringCities[currentPos] = cityToAdd;
                currentPos = (currentPos + 1) % cityCount;
            }
        }

        // 6. Create offspring chromosome and add to new population
        TSPChromosome offspring(offspringCities, 0.0);
        newPopulation.chromosomes[i] = offspring;
    }

    return newPopulation; 
}

size_t TSPRecombinator::getParentBasedOnProbability(TSPPopulation& population) {
    std::random_device rd;
    std::mt19937 gen(rd());
    std::uniform_real_distribution<> dis(0.0, 1.0);

    double randValue = dis(gen);
    double cumulativeProbability = 0.0;

    for (size_t i = 0; i < population.size; ++i) {
        cumulativeProbability += population.chromosomes[i].selectionProbability;
        if (randValue <= cumulativeProbability) {
            return i;
        }
    }

    return population.size - 1;
}