#pragma once
#include <string>

// Interface: kontrak untuk semua modifier yang bisa dibeli di shop
class IModifier {
public:
    virtual std::string getName() const = 0;
    virtual void apply(int& maxPlays, int& maxDiscards) = 0;
    virtual ~IModifier() = default;
};
