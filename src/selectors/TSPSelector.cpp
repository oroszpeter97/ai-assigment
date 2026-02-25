#include "selectors/TSPSelector.hpp"

TSPPopulation TSPSelector::select(TSPPopulation population) {
    TSPPopulation selectedPopulation(population);
    
    // Sort chromosomes by fitness in ascending order (lowest fitness first)
    std::sort(selectedPopulation.chromosomes.begin(), selectedPopulation.chromosomes.end(),
        [](const TSPChromosome &a, const TSPChromosome &b) {
            return a.fitness < b.fitness;
        }
    );

    // Assign selection probabilities based on rank
    double p = 0.5;
    selectedPopulation.chromosomes[0].selectionProbability = p;
    for (size_t i = 1; i < selectedPopulation.size; ++i) {
        if (i == selectedPopulation.size - 1) {
            double prob = pow(1-p, i);
            selectedPopulation.chromosomes[i].selectionProbability = prob;
        } else {
            double prob = p * pow(1-p, i);
            selectedPopulation.chromosomes[i].selectionProbability = prob;
        }
    }

    return selectedPopulation;
}