#include "ModifierList.h"
#include <iostream>

std::string AddPlayTimeModifier::getName() const { return "Add Play Time (+2 plays)"; }
void AddPlayTimeModifier::apply(int& maxPlays, int& maxDiscards) {
    std::cout << "[MODIFIER] AddPlayTime applied (placeholder)\n";
}

std::string AutoBlackJackModifier::getName() const { return "Auto Blackjack"; }
void AutoBlackJackModifier::apply(int& maxPlays, int& maxDiscards) {
    std::cout << "[MODIFIER] AutoBlackJack applied (placeholder)\n";
}

std::string DoubleBlackJackModifier::getName() const { return "Double Blackjack"; }
void DoubleBlackJackModifier::apply(int& maxPlays, int& maxDiscards) {
    std::cout << "[MODIFIER] DoubleBlackJack applied (placeholder)\n";
}
