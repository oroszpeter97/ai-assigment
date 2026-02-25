#pragma once

#include "recombinators/IRecombinator.hpp"
#include <algorithm>

class UniformRecombinator : public IRecombinator
{
public:
    UniformRecombinator(double swapProbability) : _swapProbability(swapProbability) {}
    ~UniformRecombinator() override = default;
    Population recombine(Population population) override;
private:
    double _swapProbability;

    Chromosome getParentBasedOnProbability(Population& population);
};