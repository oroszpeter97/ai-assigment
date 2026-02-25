#include "selectors/DiversityAndFitnessRankSelector.hpp"

Population DiversityAndFitnessRankSelector::select(Population population) {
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

    // Use selection probability as placeholder for fitness rank
    for (size_t i = 0; i < selectedPopulation.size; ++i) {
        selectedPopulation.chromosomes[i].SetSelectionProbability(i + 1);
    }

    Population selectedPopulationDiversity(selectedPopulation);

    // Calculate diversity (euclidean distance) for each chromosome
    for (size_t i = 0; i < selectedPopulationDiversity.size; ++i) {
        double diversity = euclideanDistance(i, selectedPopulation);
        selectedPopulationDiversity.chromosomes[i].SetSelectionProbability(diversity);
    }

    // Sort by diversity (descending)
    std::sort(selectedPopulationDiversity.chromosomes.begin(), selectedPopulationDiversity.chromosomes.end(),
        [](const Chromosome &a, const Chromosome &b) {
            return a.GetSelectionProbability() > b.GetSelectionProbability();
        }
    );

    // Use selection probability as placeholder for diversity rank
    for (size_t i = 0; i < selectedPopulationDiversity.size; ++i) {
        selectedPopulationDiversity.chromosomes[i].SetSelectionProbability(i + 1);
    }

    // Combine fitness and diversity ranks
    for (size_t i = 0; i < selectedPopulation.size; ++i) {
        double fitnessRank = selectedPopulation.chromosomes[i].GetSelectionProbability();
        double diversityRank = selectedPopulationDiversity.chromosomes[i].GetSelectionProbability();
        double combinedRank = fitnessRank + diversityRank;
        selectedPopulation.chromosomes[i].SetSelectionProbability(combinedRank);
    }

    // Sort by combined rank (ascending)
    std::sort(selectedPopulation.chromosomes.begin(), selectedPopulation.chromosomes.end(),
        [](const Chromosome &a, const Chromosome &b) {
            return a.GetSelectionProbability() < b.GetSelectionProbability();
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

double DiversityAndFitnessRankSelector::euclideanDistance(size_t index, const Population& population) {
    double totalDistance = 0.0;
    const Chromosome& targetChromosome = population.chromosomes[index];

    for (size_t i = 0; i < population.size; ++i) {
        if (i != index) {
            totalDistance += targetChromosome.GeneticsDistance(population.chromosomes[i]);
        }
    }

    return totalDistance;
}