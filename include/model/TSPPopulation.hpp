#pragma once

#include <vector>
#include "model/TSPChromosome.hpp"

class TSPPopulation {
public:
    std::vector<TSPChromosome> chromosomes;
    size_t size;
    size_t generation;

    TSPPopulation(size_t size, size_t numOfCities) : size(size) {
        chromosomes.reserve(size);
        for (size_t i = 0; i < size; ++i) {
            TSPChromosome tempChromosome(numOfCities);
            chromosomes.emplace_back(tempChromosome);
        }
    };

};