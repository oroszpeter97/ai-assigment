#pragma once

#include "selectors/ISelector.hpp"
#include <algorithm>

class RouletteWheelSelector : public ISelector
{
public:
    Population select(Population population) override;
};