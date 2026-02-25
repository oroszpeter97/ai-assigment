#pragma once

#include "mutators/IMutator.hpp"

class FloatMutator : public IMutator
{
public:
    FloatMutator() = default;
    Population mutate(Population population) override;

private:
    double maxStep = 0.2;
};