#pragma once

#include "model/TSPPopulation.hpp"

#include <random>

class TSPRecombinator {
public:
    TSPPopulation recombine(TSPPopulation population);

private:
    size_t getParentBasedOnProbability(TSPPopulation& population);
};