#pragma once

#include "IGameRules.hpp"
#include "UnitFactory.hpp"

class CaptureTerritoryRules : public IGameRules {
private:
    int requiredControlPoints_;
public:
    explicit CaptureTerritoryRules(int numPoints = 3);

    std::string getModeName() const override;
    void setup(GameSessionState& state) override;
    void onTurnEnd(GameSessionState& state) override;
    bool isVictory(const GameSessionState& state) const override;
    bool isDefeat(const GameSessionState& state) const override;
    int getMaxActionsPerTurn() const override;
    int getStartingPlayer() const override;
};

class SurvivalRules : public IGameRules {
private:
    int maxWaves_;
public:
    explicit SurvivalRules(int totalWaves = 15);

    std::string getModeName() const override;
    void setup(GameSessionState& state) override;
    void onTurnEnd(GameSessionState& state) override;
    bool isVictory(const GameSessionState& state) const override;
    bool isDefeat(const GameSessionState& state) const override;
    int getMaxActionsPerTurn() const override;
    int getStartingPlayer() const override;
};