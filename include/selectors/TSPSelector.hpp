#pragma once

#include "model/TSPPopulation.hpp"
#include <algorithm>
#include <cmath>

class TSPSelector{
public:
    TSPPopulation select(TSPPopulation population);
};
