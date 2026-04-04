#pragma once
#include "IModifier.h"

class AddPlayTimeModifier : public IModifier {
public:
    std::string getName() const override;
    void apply(int& maxPlays, int& maxDiscards) override;
};

class AutoBlackJackModifier : public IModifier {
public:
    std::string getName() const override;
    void apply(int& maxPlays, int& maxDiscards) override;
};

class DoubleBlackJackModifier : public IModifier {
public:
    std::string getName() const override;
    void apply(int& maxPlays, int& maxDiscards) override;
};
