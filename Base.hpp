#pragma once 

#include "Observer.hpp"
#include "Attributes.hpp"
#include "UnitFactory.hpp"
#include "GameField.hpp"
#include "Building.hpp"
#include <vector>
#include <cstddef>
#include <set>
#include <ostream>

class Base : public IObserver {
private:
    int x;
    int y;
    Health health;
    Armor armor;
    int resources;
    std::size_t maxUnits;
    std::vector<int> ownedUnitIds;
    std::vector<Building> buildings;
    std::set<std::string> completedResearches;

public:
    Base(int posX, int posY, int maxHp, int armVal, int startResources, std::size_t maxBaseUnits);
    ~Base() override = default;

    int getX() const;
    int getY() const;
    const Health& getHealth() const;
    const Armor& getArmor() const;
    int getResources() const;
    std::size_t getMaxUnits() const;
    std::size_t getActiveUnitCount() const;
    bool hasUnit(int unitId) const;

    void addResources(int amount);
    void spendResources(int amount);
    void takeDamage(int rawDamage);

    void createUnit(GameField& field, const UnitFactory& factory, UnitVariant variant, int spawnX, int spawnY);

    void removeUnit(int unitId);

    void detachFromField(GameField& field);

    void onUnitEvent(const UnitEvent& event) override;

    const Building& buildBuilding(const std::string& type, int buildX, int buildY, int cost);
    const Building* getBuildingByID(int buildingID) const;
    bool hasBuildingAt(int checkX, int checkY) const;
    const std::vector<Building>& getBuildings() const;

    void research(const std::string& techName, int cost);
    bool hasResearch(const std::string& techName) const;
    const std::set<std::string>& getResearches() const;

    void distributeResources(const std::string& resourceType, int buildingID, int amount);

    const std::vector<int>& getOwnedUnitIDs() const;
    void restoreState(int posX, int posY, int currentHp, int res,
        const std::vector<int>& unitIDs,
        const std::vector<Building>& restoredBuildings,
        const std::set<std::string>& restoredResearches);

};



std::ostream& operator<<(std::ostream& os, const Base& base);