#pragma once

#include "model/Population.hpp"

class IRecombinator
{
public:
    virtual ~IRecombinator() = default;
    virtual Population recombine(Population population) = 0;
};