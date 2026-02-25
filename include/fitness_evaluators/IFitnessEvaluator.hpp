#pragma once

#include "model/Population.hpp"

class IFitnessEvaluator
{
public:
    virtual ~IFitnessEvaluator() = default;
    virtual Population evaluate(Population population) = 0;
};