#pragma once

#include <vector>
#include "Chromosome.hpp"

class Population
{
public:
    std::vector<Chromosome> chromosomes;
    size_t size;
    size_t generation;

    Population(std::vector<Chromosome> chromosomes, size_t size, size_t generation)
        : chromosomes(chromosomes), size(size), generation(generation) {}
    
    Population(size_t size, size_t geneCount, double lowerBoundInit, double upperBoundInit);

    Population(Population const& original) 
        : chromosomes(original.chromosomes), size(original.size), generation(original.generation) {}

    void DeepCopy(Population const& original);
};

