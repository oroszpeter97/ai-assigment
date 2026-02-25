#pragma once

#include "model/Population.hpp"

class ISelector
{
public:
    virtual ~ISelector() = default;
    virtual Population select(Population population) = 0;
};