#pragma once

#include "model/TSPPopulation.hpp"
#include "model/City.hpp"

class TSPFitnessEvaluator {
public:
    TSPPopulation evaluate(const TSPPopulation& population, const std::vector<City>& cities);
};