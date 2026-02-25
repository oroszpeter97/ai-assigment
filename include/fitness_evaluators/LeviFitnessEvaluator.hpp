#pragma once

#include "fitness_evaluators/IFitnessEvaluator.hpp"

class LeviFitnessEvaluator : public IFitnessEvaluator
{
public:
    LeviFitnessEvaluator() = default;
    ~LeviFitnessEvaluator() override = default;
    Population evaluate(Population population) override;
private:
    double evaluate(const Chromosome& chromosome);
};