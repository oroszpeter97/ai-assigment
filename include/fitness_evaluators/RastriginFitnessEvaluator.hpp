#pragma once

#include "fitness_evaluators/IFitnessEvaluator.hpp"

class RastriginFitnessEvaluator : public IFitnessEvaluator
{
public:
    RastriginFitnessEvaluator() = default;
    ~RastriginFitnessEvaluator() override = default;
    Population evaluate(Population population) override;

private:
    double evaluate(const Chromosome& chromosome);
};