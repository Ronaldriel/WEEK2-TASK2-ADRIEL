#pragma once
#include "Card.h"
#include <vector>

class ScoringSystem {
public:
    int calculateScore(const std::vector<Card>& cards) const;
};
