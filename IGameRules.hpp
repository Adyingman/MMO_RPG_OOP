#pragma once

#include "GameSessionState.hpp"
#include <string>

class IGameRules {
public:
    virtual ~IGameRules() = default;

    virtual std::string getModeName() const = 0;
    virtual void setup(GameSessionState& state) = 0;
    virtual void onTurnEnd(GameSessionState& state) = 0;
    virtual bool isVictory(const GameSessionState& state) const = 0;
    virtual bool isDefeat(const GameSessionState& state) const = 0;
    virtual int getMaxActionsPerTurn() const = 0;
    virtual int getStartingPlayer() const = 0;
};