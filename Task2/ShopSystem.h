#pragma once
#include "IModifier.h"
#include <vector>

class ShopSystem {
public:
    void enterShop(int currentRound, std::vector<IModifier*>& activeModifiers);
};
