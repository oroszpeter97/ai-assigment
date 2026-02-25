#pragma once

#include "model/Population.hpp"

class IMutator
{
public:
    virtual ~IMutator() = default;
    virtual Population mutate(Population population) = 0;
};