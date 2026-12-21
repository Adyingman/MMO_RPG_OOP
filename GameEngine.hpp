#pragma once

#include "GameMemento.hpp"
#include "GameField.hpp"
#include "Terrain.hpp"
#include "Base.hpp"
#include "NeutralObject.hpp"
#include "UnitFactory.hpp"

class GameEngine {
private:
    GameField& field_;
    TerrainMap& terrainMap_;
    Base& playerBase_;
    GameProgressData progress_;

    InfantryFactory infantryFactory_;
    ArcherFactory archerFactory_;
    CavalryFactory cavalryFactory_;

    std::unique_ptr<Unit> createUnitInstance(const std::string& type, int x, int y) const;

public:
    GameEngine(GameField& field, TerrainMap& terrainMap, Base& base);

    void advanceTurn();
    const GameProgressData& getProgress() const;

    GameMemento createMemento() const;
    void restore(const GameMemento& memento);
};