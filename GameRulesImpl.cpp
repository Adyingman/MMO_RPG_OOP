#include "GameRulesImpl.hpp"
#include "NeutralObject.hpp"
#include <algorithm>

CaptureTerritoryRules::CaptureTerritoryRules(int numPoints)
    : requiredControlPoints_(std::clamp(numPoints, 3, 5)) {
}

std::string CaptureTerritoryRules::getModeName() const {
    return "Capture Territory";
}

void CaptureTerritoryRules::setup(GameSessionState& state) {
    state.playerBase.detachFromField(state.field);
    state.field.clearAll();
    state.scores = { 0, 0 };
    state.turnNumber = 1;
    state.currentPlayer = getStartingPlayer();
    state.isFinished = false;
    state.outcomeMessage.clear();

    state.controlPoints.clear();
    state.pointOwners.clear();
    const std::vector<std::pair<int, int>> candidates = {
        { 3, 3 },{ 6, 6 },{ 9, 9 },{ 3, 9 },{ 9, 3 }
    };
    for (int i = 0; i < requiredControlPoints_; ++i) {
        auto [cx, cy] = candidates[i];
        state.controlPoints.emplace_back(cx, cy);
        state.pointOwners.push_back(0); // 0 = нейтральная точка
        state.terrainMap.setNeutralObjectAt(cx, cy, std::make_shared<Altar>(cx, cy));
    }

    InfantryFactory infFactory;
    ArcherFactory archFactory;

    state.playerBase.createUnit(state.field, infFactory, UnitVariant::First, 1, 1);
    state.playerBase.createUnit(state.field, archFactory, UnitVariant::First, 1, 2);

    if (state.playerCount == 2) {
        state.field.addUnit(infFactory.createUnit(UnitVariant::Second, 10, 10), 10, 10);
        state.field.addUnit(archFactory.createUnit(UnitVariant::Second, 10, 9), 10, 9);
    }

    if (state.logger) {
        state.logger->log(LogEvent("INFO", "RULES", "Setup CaptureTerritoryRules with " +
            std::to_string(requiredControlPoints_) + " control points for " +
            std::to_string(state.playerCount) + " player(s)"));
    }
}

void CaptureTerritoryRules::onTurnEnd(GameSessionState& state) {
    for (std::size_t i = 0; i < state.controlPoints.size(); ++i) {
        auto [cx, cy] = state.controlPoints[i];
        const Unit* unitOnPoint = state.field.getUnit(cx, cy);
        if (unitOnPoint != nullptr && !unitOnPoint->getHealth().isZero()) {
            int owner = 1;
            if (state.playerCount == 2 && !state.playerBase.hasUnit(unitOnPoint->getId())) {
                owner = 2;
            }
            if (state.pointOwners[i] != owner) {
                state.pointOwners[i] = owner;
                state.scores[owner - 1] += 100;
                if (state.logger) {
                    state.logger->log(LogEvent("INFO", "RULES",
                        "Player " + std::to_string(owner) + " captured control point (" +
                        std::to_string(cx) + "," + std::to_string(cy) + ")! Score: " +
                        std::to_string(state.scores[owner - 1])));
                }
            }
        }
    }
}

bool CaptureTerritoryRules::isVictory(const GameSessionState& state) const {
    if (state.pointOwners.empty()) {
        return false;
    }
    if (state.playerCount == 1) {
        for (int owner : state.pointOwners) {
            if (owner != 1) return false;
        }
        return true;
    }
    int p1Points = 0, p2Points = 0;
    for (int owner : state.pointOwners) {
        if (owner == 1) p1Points++;
        if (owner == 2) p2Points++;
    }
    int total = static_cast<int>(state.pointOwners.size());
    return (p1Points == total) || (p2Points == total);
}

bool CaptureTerritoryRules::isDefeat(const GameSessionState& state) const {
    return state.playerBase.getHealth().isZero() ||
        (state.field.empty() && state.playerBase.getResources() < 50);
}

int CaptureTerritoryRules::getMaxActionsPerTurn() const {
    return 2; // 2 действия за ход
}

int CaptureTerritoryRules::getStartingPlayer() const {
    return 1;
}



SurvivalRules::SurvivalRules(int totalWaves)
    : maxWaves_(totalWaves > 0 ? totalWaves : 15) {
}

std::string SurvivalRules::getModeName() const {
    return "Survival (15 Waves)";
}

void SurvivalRules::setup(GameSessionState& state) {
    state.playerBase.detachFromField(state.field);
    state.field.clearAll();
    state.scores = { 0, 0 };
    state.turnNumber = 1;
    state.currentPlayer = getStartingPlayer();
    state.currentWave = 1;
    state.totalWaves = maxWaves_;
    state.spawnedEnemiesCount = 0;
    state.bossSpawned = false;
    state.isFinished = false;
    state.outcomeMessage.clear();

    InfantryFactory infFactory;
    state.playerBase.createUnit(state.field, infFactory, UnitVariant::First, 1, 1);

    CavalryFactory cavFactory;
    state.field.addUnit(cavFactory.createUnit(UnitVariant::First, 10, 10), 10, 10);
    state.spawnedEnemiesCount = 1;

    if (state.logger) {
        state.logger->log(LogEvent("INFO", "RULES", "Setup SurvivalRules: survive " +
            std::to_string(maxWaves_) + " waves! Wave 1 spawned."));
    }
}

void SurvivalRules::onTurnEnd(GameSessionState& state) {
    if (isDefeat(state) || isVictory(state)) {
        return;
    }

    state.currentWave++;
    int waveDamage = 20 + state.currentWave * 10; // Каждая волна сильнее предыдущей
    state.scores[0] += 50;

    if (state.currentWave == maxWaves_) {
        state.bossSpawned = true;
        waveDamage += 100; // Атака финального босса на 15-й волне
        if (state.logger) {
            state.logger->log(LogEvent("ALERT", "RULES", "FINAL WAVE " + std::to_string(state.currentWave) +
                ": BOSS arrived! Siege damage: " + std::to_string(waveDamage)));
        }
    }
    else if (state.currentWave < maxWaves_) {
        if (state.logger) {
            state.logger->log(LogEvent("INFO", "RULES", "Wave " + std::to_string(state.currentWave) +
                "/" + std::to_string(maxWaves_) + " attacks base for " +
                std::to_string(waveDamage) + " damage"));
        }
    }

    state.playerBase.takeDamage(waveDamage);
}

bool SurvivalRules::isVictory(const GameSessionState& state) const {
    return !state.playerBase.getHealth().isZero() && state.currentWave > maxWaves_;
}

bool SurvivalRules::isDefeat(const GameSessionState& state) const {
    return state.playerBase.getHealth().isZero();
}

int SurvivalRules::getMaxActionsPerTurn() const {
    return 2;
}

int SurvivalRules::getStartingPlayer() const {
    return 1;
}