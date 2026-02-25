#include "metrics_analizers/TSPMetricsAnalizer.hpp"

void TSPMetricsAnalizer::addGenerationData(TSPPopulation population, size_t numOfGenerations) {
    _genNumbers.push_back(numOfGenerations);
    _populationSizes.push_back(static_cast<double>(population.size));

    double bestFitness = population.chromosomes[0].fitness;
    double worstFitness = population.chromosomes[0].fitness;
    double totalFitness = 0.0;

    for (const auto& chromosome : population.chromosomes) {
        if (chromosome.fitness < bestFitness) {
            bestFitness = chromosome.fitness;
        }
        if (chromosome.fitness > worstFitness) {
            worstFitness = chromosome.fitness;
        }
        totalFitness += chromosome.fitness;
    }

    double averageFitness = totalFitness / static_cast<double>(population.size);

    _bestFitnessValues.push_back(bestFitness);
    _averageFitnessValues.push_back(averageFitness);
    _worstFitnessValues.push_back(worstFitness);
}

void TSPMetricsAnalizer::exportMetrics(const std::string& filename) {
    // Create metrics folder if it doesn't exist
    std::string folderName = "tsp_metrics";
    std::system(("mkdir -p " + folderName).c_str());

    for (size_t i = 0; i < _genNumbers.size(); ++i) {
        std::string generationFileName = 
        folderName + "/generation_" + std::to_string(_genNumbers[i]) + 
        "_size_" + std::to_string(static_cast<int>(_populationSizes[i])) + "_metrics.csv";

        std::ofstream genFile(generationFileName);
        if (!genFile.is_open()) {
            throw std::runtime_error("Could not open file for writing TSP generation metrics.");
        }

        genFile << "BestFitness,AverageFitness,WorstFitness\n";
        for (size_t j = 0; j <= i; ++j) {
            genFile << _bestFitnessValues[j] << ","
                    << _averageFitnessValues[j] << ","
                    << _worstFitnessValues[j] << "\n";
        }

        genFile.close();
    }
}