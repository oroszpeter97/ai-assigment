#pragma once

#include <vector>
#include <algorithm>
#include <string>

class TSPChromosome {
public:
    std::vector<int> cities;
    double fitness;
    double selectionProbability;

    TSPChromosome(std::vector<int> cities, double fitness)
        : cities(cities), fitness(fitness), selectionProbability(0.0) {}

    TSPChromosome(size_t cityCount) : fitness(0.0), selectionProbability(0.0) {
        cities.resize(cityCount);
        for (size_t i = 0; i < cityCount; ++i) {
            cities[i] = i;
        }
        // Shuffle cities to create a random tour
        std::random_shuffle(cities.begin(), cities.end());
    }

    std::string toString() const {
        std::string result = "Tour: ";
        for (const auto& city : cities) {
            result += std::to_string(city) + " ";
        }
        result += "| Fitness: " + std::to_string(fitness) + " | Selection Probability: " + std::to_string(selectionProbability);
        return result;
    }
    
};