#include "GameSession.h"
#include <iostream>

GameSession::GameSession() {}

GameSession::~GameSession() {
    for (auto* m : activeModifiers)
        delete m;
}

// Fase 1: Bagikan kartu ke tangan player
void GameSession::dealCards() {
    deck.deal(hand);
    std::cout << "[DEAL] Hand ready\n";
}

// Fase 2: Player memilih play atau discard
void GameSession::playerAction() {
    std::cout << "[ACTION] Player chose to play hand (placeholder)\n";
    scorer.calculateScore(hand);
}

// Fase 3: Cek apakah ronde menang atau kalah
void GameSession::checkWinLose(int round) {
    std::cout << "[CHECK] Win/lose condition evaluated for round " << round << " (placeholder)\n";
}

// Fase 4: Apply modifier yang dibeli ronde sebelumnya
void GameSession::applyModifiers() {
    if (activeModifiers.empty()) return;
    int maxPlays = 5, maxDiscards = 3;
    for (auto* mod : activeModifiers)
        mod->apply(maxPlays, maxDiscards);
    activeModifiers.clear();
}

// Fase 5: Buka shop, player bisa beli modifier
void GameSession::shopPhase(int round) {
    shop.enterShop(round, activeModifiers);
}

// Fase 6: Lanjut ke ronde berikutnya
void GameSession::advanceRound(int round) {
    if (round < ROUNDS - 1)
        std::cout << "[ADVANCE] Moving to round " << (round + 2) << "\n";
    else
        std::cout << "[ADVANCE] Game complete!\n";
}

// ── Game loop utama (INVARIANT: urutan fase tidak boleh berubah) ──
void GameSession::run() {
    std::cout << "=== RUN START ===\n";

    for (int round = 0; round < ROUNDS; round++) {
        std::cout << "\nRound " << (round + 1) << "\n";

        applyModifiers();        // fase 0: apply modifier dari ronde sebelumnya
        dealCards();             // fase 1: bagikan kartu
        playerAction();          // fase 2: player play/discard
        checkWinLose(round + 1); // fase 3: cek menang/kalah

        if (round < ROUNDS - 1)
            shopPhase(round + 1); // fase 4: shop

        advanceRound(round);     // fase 5: advance
    }

    std::cout << "\n=== RUN END ===\n";
}
