#include <stdio.h>
#include <vector>
#include <iostream>

// Genetic Algorithms
#include "genetic_algorithms/GeneticAlgorithm.hpp"
#include "genetic_algorithms/TSPGeneticAlgorithm.hpp"
#include "genetic_algorithms/RastriginGeneticAlgorithm.hpp"

// Populations
#include "model/Population.hpp"
#include "model/TSPPopulation.hpp"
#include "model/City.hpp"

// Fitness Evaluators
#include "fitness_evaluators/RastriginFitnessEvaluator.hpp"
#include "fitness_evaluators/BoothFitnessEvaluator.hpp"
#include "fitness_evaluators/LeviFitnessEvaluator.hpp"
#include "fitness_evaluators/TSPFitnessEvaluator.hpp"

// Selectors
#include "selectors/RouletteWheelSelector.hpp"
#include "selectors/RankSelector.hpp"
#include "selectors/DiversityAndFitnessRankSelector.hpp"
#include "selectors/TSPSelector.hpp"

// Recombinators
#include "recombinators/MultipointCrossoverRecombinator.hpp"
#include "recombinators/UniformRecombinator.hpp"
#include "recombinators/TSPRecombinator.hpp"

// Mutators
#include "mutators/FloatMutator.hpp"
#include "mutators/TSPMutator.hpp"

// Metrics Analizers
#include "metrics_analizers/MetricsAnalizer.hpp"
#include "metrics_analizers/TSPMetricsAnalizer.hpp"
#include "metrics_analizers/RastriginMetricsAnalizer.hpp"

int main() {
    GeneticAlgorithm geneticAlgorithm;

    // Populations
    std::vector<Population> populations;
    populations.push_back(Population(5, 2, -1.0, 1.0));
    populations.push_back(Population(10, 2, -1.0, 1.0));
    populations.push_back(Population(20, 2, -1.0, 1.0));
    populations.push_back(Population(50, 2, -1.0, 1.0));
    populations.push_back(Population(100, 2, -1.0, 1.0));

    // Fitness Evaluators
    std::vector<IFitnessEvaluator*> fitnessEvaluators;
    fitnessEvaluators.push_back(new RastriginFitnessEvaluator());
    fitnessEvaluators.push_back(new BoothFitnessEvaluator());
    fitnessEvaluators.push_back(new LeviFitnessEvaluator());

    // Selectors
    std::vector<ISelector*> selectors;
    selectors.push_back(new RouletteWheelSelector());
    selectors.push_back(new RankSelector());
    selectors.push_back(new DiversityAndFitnessRankSelector());

    // Recombinators
    UniformRecombinator uniformRecombinator(0.5);
    MultipointCrossoverRecombinator multipointCrossoverRecombinator(1);

    // Mutators
    FloatMutator floatMutator;

    // Generations
    std::vector<size_t> generations;
    generations.push_back(5);
    generations.push_back(10);
    generations.push_back(20);
    generations.push_back(50);
    generations.push_back(100);

    // Metrics Analizers
    MetricsAnalizer metricsAnalizer;

    metricsAnalizer.cleanup();

    // Float Genetic Algorithm Runs
    for (auto& population : populations) {
        for (auto& genCount : generations) {
            for (auto& fitnessEvaluator : fitnessEvaluators) {
                for (auto& selector : selectors) {
                    Population popCopy(population);
                    Chromosome bestChromosome = geneticAlgorithm.run(
                        popCopy,
                        floatMutator,
                        uniformRecombinator,
                        *fitnessEvaluator,
                        *selector,
                        genCount,
                        metricsAnalizer
                    );

                    std::cout << "Population Size: " << population.size
                              << ", Generations: " << genCount
                              << ", Fitness Evaluator: " << typeid(*fitnessEvaluator).name()
                              << ", Selector: " << typeid(*selector).name()
                              << ", Best Chromosome Fitness: " << bestChromosome.GetFitness()
                              << std::endl;
                }
            }
        }
                    
    }

    // Rastrigin Genetic Algorithm Run
    RastriginGeneticAlgorithm rastriginGeneticAlgorithm;

    std::vector<size_t> rastriginGenerations = {5, 10, 20, 50, 100};
    std::vector<Population> rastriginPopulations;
    rastriginPopulations.push_back(Population(3, 2, -1, 1));
    rastriginPopulations.push_back(Population(4, 2, -1, 1));
    rastriginPopulations.push_back(Population(5, 2, -1, 1));
    rastriginPopulations.push_back(Population(10, 2, -1, 1));
    rastriginPopulations.push_back(Population(100, 2, -1, 1));
    RastriginMetricsAnalizer rastriginMetricsAnalizer;

    std::vector<IRecombinator*> rastriginRecombinators;
    rastriginRecombinators.push_back(new MultipointCrossoverRecombinator(1));
    rastriginRecombinators.push_back(new MultipointCrossoverRecombinator(2));
    rastriginRecombinators.push_back(new MultipointCrossoverRecombinator(5));
    rastriginRecombinators.push_back(new UniformRecombinator(0.5));

    rastriginMetricsAnalizer.cleanup();

    for (auto& population: rastriginPopulations) {
        for (auto& genCount : rastriginGenerations) {
            for (auto& recombinator : rastriginRecombinators) {
                Population popCopy(population);
                Chromosome bestChromosome = rastriginGeneticAlgorithm.run(
                    popCopy,
                    floatMutator,
                    *recombinator,
                    *fitnessEvaluators[0],  // Rastrigin Fitness Evaluator
                    *selectors[1], // Rank Selector
                    genCount,
                    rastriginMetricsAnalizer
                );

                std::cout << "Rastrigin Population Size: " << population.size
                            << ", Generations: " << genCount
                            << ", Selector: " << typeid(*selectors[1]).name()
                            << ", Best Chromosome Fitness: " << bestChromosome.GetFitness()
                            << std::endl;
                
            }
        }
    }

    // TSP Genetic Algorithm Run
    std::vector<City> cities = {
        City(1.0, 1.0),
        City(4.0, 2.0),
        City(5.0, 2.0),
        City(6.0, 4.0),
        City(4.0, 4.0),
        City(3.0, 6.0),
        City(1.0, 5.0),
        City(2.0, 3.0)
    };

    TSPFitnessEvaluator tspFitnessEvaluator;
    TSPSelector* tspSelector;
    TSPRecombinator* tspRecombinator;
    TSPMutator* tspMutator;
    std::vector<size_t> tspGenerations = {5, 10, 20, 50, 100};
    TSPMetricsAnalizer tspMetricsAnalizer;

    TSPGeneticAlgorithm tspGeneticAlgorithm;

    tspMetricsAnalizer.cleanup();

    for (auto& genCount : tspGenerations) {
        TSPPopulation tspPopulation(25, cities.size()); 
        TSPChromosome bestTSPChromosome = tspGeneticAlgorithm.run(
            tspPopulation,
            genCount,
            tspFitnessEvaluator,
            *tspSelector,
            *tspRecombinator,
            *tspMutator,
            cities,
            tspMetricsAnalizer
        );

        std::cout << "TSP Generations: " << genCount
              << ", Best Chromosome : " << bestTSPChromosome.toString()
              << std::endl;
    }

    return 0;
}
