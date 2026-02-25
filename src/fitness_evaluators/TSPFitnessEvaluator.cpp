#include "fitness_evaluators/TSPFitnessEvaluator.hpp"

TSPPopulation TSPFitnessEvaluator::evaluate(const TSPPopulation& population, const std::vector<City>& cities) {
    // Implementation of fitness evaluation for TSPPopulation
    TSPPopulation evaluatedPopulation = population; 

    for (auto& chromosome : evaluatedPopulation.chromosomes) {
        double totalDistance = 0.0;

        for (size_t i = 0; i < chromosome.cities.size(); ++i) {
            const City& fromCity = cities[chromosome.cities[i]];
            const City& toCity = cities[chromosome.cities[(i + 1) % chromosome.cities.size()]]; // AI suggested this wrap-around, but I am stealing this lol.
            totalDistance += fromCity.distanceTo(toCity);
        }

        chromosome.fitness = totalDistance;
    }

    return evaluatedPopulation;
}