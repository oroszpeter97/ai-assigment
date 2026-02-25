#pragma once

#include "recombinators/IRecombinator.hpp"
#include <algorithm>

class MultipointCrossoverRecombinator : public IRecombinator
{
public:
    MultipointCrossoverRecombinator(size_t pointCount) : _pointCount(pointCount) {}
    ~MultipointCrossoverRecombinator() override = default;
    Population recombine(Population population) override;
    size_t getPointCount() const { return _pointCount; }

private:
    Chromosome recombine(const Chromosome& parent1, const Chromosome& parent2);
    Chromosome getParentBasedOnProbability(Population& population);
    size_t _pointCount;
};