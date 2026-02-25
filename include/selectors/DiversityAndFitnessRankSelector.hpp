#pragma once

#include "selectors/ISelector.hpp"
#include <algorithm>

class DiversityAndFitnessRankSelector : public ISelector
{
public:
    Population select(Population population) override;

private :
    double euclideanDistance(size_t index, const Population& population);
};