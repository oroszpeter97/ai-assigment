#include "metrics_analizers/RastriginMetricsAnalizer.hpp"
#include <fstream>

void RastriginMetricsAnalizer::cleanup() {
    // Delete metrics folder
    std::string folderName = "rastrigin_metrics";
    std::system(("rm -rf " + folderName).c_str());
}

void RastriginMetricsAnalizer::addGenerationData(Population population, IFitnessEvaluator& fitnessEvaluator, ISelector& selector, size_t numOfGenerations, IRecombinator& recombinator) {
    // Add generation number
    _genNumbers.push_back(numOfGenerations);
    _generationCounts.push_back(population.generation);

    // Add best fitness 
    double bestFitness = population.chromosomes[0].GetFitness();
    double worstFitness = population.chromosomes[0].GetFitness();
    double totalFitness = 0.0;

    for (const auto& chromosome : population.chromosomes) {
        if (chromosome.GetFitness() < bestFitness) {
            bestFitness = chromosome.GetFitness();
        }

        if (chromosome.GetFitness() > worstFitness) {
            worstFitness = chromosome.GetFitness();
        }
        totalFitness += chromosome.GetFitness();
    }

    double averageFitness = totalFitness / static_cast<double>(population.chromosomes.size());

    _bestFitnessValues.push_back(bestFitness);
    _worstFitnessValues.push_back(worstFitness);
    _averageFitnessValues.push_back(averageFitness);

    _populationSizes.push_back(static_cast<double>(population.size));
    _fitnessEvaluators.push_back(&fitnessEvaluator);
    _selectors.push_back(&selector);
    _recombinationCount = dynamic_cast<MultipointCrossoverRecombinator*>(&recombinator) ? 
        dynamic_cast<MultipointCrossoverRecombinator*>(&recombinator)->getPointCount() : 0.5;
    _recombinators.push_back(&recombinator);
}

void RastriginMetricsAnalizer::exportMetrics(const std::string& filename) {
    // Create metrics folder if it doesn't exist
    std::string folderName = "rastrigin_metrics";
    std::system(("mkdir -p " + folderName).c_str());

    // Export overall metrics
    for (size_t i = 0; i < _genNumbers.size(); ++i) {
        std::string generationFileName = 
        folderName + "/generation_" + std::to_string(_genNumbers[i]) + 
        "size_" + std::to_string(static_cast<int>(_populationSizes[i])) + 
        typeid(*_recombinators[i]).name() + std::to_string(_recombinationCount) + "_metrics.csv";

        std::ofstream genFile(generationFileName);
        if (!genFile.is_open()) {
            throw std::runtime_error("Could not open file for writing generation metrics.");
        }

        genFile << "Generation,PopulationSize,BestFitness,AverageFitness,WorstFitness,RecombinationCount,RecombinatorType\n";
        for (size_t j = 0; j <= i; ++j) {
            genFile << _generationCounts[j] << ","
                    << static_cast<int>(_populationSizes[j]) << ","
                    << _bestFitnessValues[j] << ","
                    << _averageFitnessValues[j] << ","
                    << _worstFitnessValues[j] << ","
                    << _recombinationCount << "," 
                    << typeid(*_recombinators[j]).name() << "\n";
        }

        genFile.close();
    }
}