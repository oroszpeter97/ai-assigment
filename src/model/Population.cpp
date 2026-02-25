#include "model/Population.hpp"

Population::Population(size_t size, size_t geneCount, double lowerBoundInit, double upperBoundInit) {
    this->size = size;
    this->generation = 0;
    this->chromosomes.reserve(size);
    
    for (size_t i = 0; i < size; ++i) {
        Chromosome chromosome(lowerBoundInit, upperBoundInit, geneCount);
        this->chromosomes.push_back(chromosome);
    }
}

void Population::DeepCopy(Population const& original) {
    this->size = original.size;
    this->generation = original.generation;
    this->chromosomes = original.chromosomes;
}