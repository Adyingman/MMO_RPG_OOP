#pragma once

#include "GameField.hpp"
#include "Terrain.hpp"
#include "Base.hpp"
#include "NeutralObject.hpp"
#include "UnitFactory.hpp"
#include <string>
#include <memory>

class GameMediator {
private:
    GameField& field;
    TerrainMap& terrainMap;
    Base& playerBase;

    InfantryFactory infantryFactory;
    ArcherFactory archerFactory;
    CavalryFactory cavalryFactory;

    Unit* findUnitByID(int unitID);
    const Unit* findUnitByID(int unitID) const;
    std::pair<const UnitFactory*, UnitVariant> resolveUnitSpec(const std::string& unitTypeStr) const;

public:
    GameMediator(GameField& gameField, TerrainMap& map, Base& base);

    std::string createUnit(const std::string& unitType, int x, int y);
    std::string moveUnit(int unitID, int toX, int toY);
    std::string attack(int attackerID, int targetID);
    std::string collectResource(int unitID, int x, int y);
    std::string heal(int healerID, int targetID);

    std::string buildBuilding(const std::string& buildingType, int x, int y);
    std::string research(const std::string& techName);
    std::string distributeResources(const std::string& resourceType, int buildingID, int amount);
    std::string produceUnit(const std::string& unitType, int buildingID);

    std::string getStats(const std::string& category = "all") const;
};