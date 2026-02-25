#pragma once

#include "model/TSPPopulation.hpp"
#include <random>

class TSPMutator {
public:
    TSPPopulation mutate(TSPPopulation population);
};