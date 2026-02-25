#include "selectors/RouletteWheelSelector.hpp"
#include <algorithm>

Population RouletteWheelSelector::select(Population population) {
    Population selectedPopulation(population);
    
    // Total fitness
    double fitnessSum = 0.0;
    for (const auto& chromosome : selectedPopulation.chromosomes) {
        fitnessSum += chromosome.GetFitness();
    }

    // Relative fitness
    for (auto& chromosome : selectedPopulation.chromosomes) {
        chromosome.SetSelectionProbability(chromosome.GetFitness() / fitnessSum);
    }
    
    // Sort by selection probability
    std::sort(selectedPopulation.chromosomes.begin(), selectedPopulation.chromosomes.end(),
        [](const Chromosome &a, const Chromosome &b) {
            return a.GetSelectionProbability() < b.GetSelectionProbability();
        }
    );

    // Invert selection probabilities to make lower fitness more likely to be selected
    size_t halfSize = selectedPopulation.size / 2;
    for (int i = 0; i < halfSize; ++i) {
        // Store first probability
        double tempProb = selectedPopulation.chromosomes[i].GetSelectionProbability();
        // Set first probability to last chromosome's probability
        selectedPopulation.chromosomes[i].SetSelectionProbability(
            selectedPopulation.chromosomes[selectedPopulation.size - 1 - i].GetSelectionProbability()
        );
        // Set last chromosome's probability to first chromosome's probability
        selectedPopulation.chromosomes[selectedPopulation.size - 1 - i].SetSelectionProbability(tempProb);
    }

    return selectedPopulation;
}