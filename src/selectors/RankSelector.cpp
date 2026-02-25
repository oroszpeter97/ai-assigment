#include "selectors/RankSelector.hpp"
#include <iostream>

Population RankSelector::select(Population population) {
    Population selectedPopulation(population);
    
    // Sort chromosomes by fitness in ascending order (lowest fitness first)
    std::sort(selectedPopulation.chromosomes.begin(), selectedPopulation.chromosomes.end(),
        [](const Chromosome &a, const Chromosome &b) {
            return a.GetFitness() < b.GetFitness();
        }
    );

    // Assign selection probabilities based on rank
    double p = 0.5;
    selectedPopulation.chromosomes[0].SetSelectionProbability(p);
    for (size_t i = 1; i < selectedPopulation.size; ++i) {
        if (i == selectedPopulation.size - 1) {
            double prob = pow(1-p, i);
            selectedPopulation.chromosomes[i].SetSelectionProbability(prob);
        } else {
            double prob = p * pow(1-p, i);
            selectedPopulation.chromosomes[i].SetSelectionProbability(prob);
        }
    }

    return selectedPopulation;
}