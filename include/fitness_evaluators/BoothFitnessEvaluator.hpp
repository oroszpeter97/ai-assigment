#pragma once

#include "fitness_evaluators/IFitnessEvaluator.hpp"

class BoothFitnessEvaluator : public IFitnessEvaluator
{
public:
    BoothFitnessEvaluator() = default;
    ~BoothFitnessEvaluator() override = default;
    Population evaluate(Population population) override;
private:
    double evaluate(const Chromosome& chromosome);
};