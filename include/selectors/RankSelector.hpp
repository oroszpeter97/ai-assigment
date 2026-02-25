#pragma once

#include "selectors/ISelector.hpp"
#include <algorithm>

class RankSelector : public ISelector
{
public:
    Population select(Population population) override;
};