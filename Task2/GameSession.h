#pragma once
#include "Deck.h"
#include "ScoringSystem.h"
#include "ShopSystem.h"
#include "IModifier.h"
#include <vector>

// GameSession: sutradara game loop
// Hanya mengatur URUTAN fase, tidak berisi logika gameplay apapun
class GameSession {
    Deck          deck;
    ScoringSystem scorer;
    ShopSystem    shop;

    std::vector<Card>       hand;
    std::vector<IModifier*> activeModifiers;

    static const int ROUNDS = 4;

    // Fase-fase (urutan ini adalah invariant)
    void dealCards();
    void playerAction();
    void checkWinLose(int round);
    void applyModifiers();
    void shopPhase(int round);
    void advanceRound(int round);

public:
    GameSession();
    ~GameSession();
    void run();
};
