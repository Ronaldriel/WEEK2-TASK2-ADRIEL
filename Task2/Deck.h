#pragma once
#include "Card.h"
#include <vector>

class Deck {
public:
    void deal(std::vector<Card>& hand);    // bagikan kartu ke tangan
    void discard(std::vector<Card>& hand); // buang kartu dari tangan
};
