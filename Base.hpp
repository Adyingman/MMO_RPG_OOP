#pragma once 

#include "Observer.hpp"
#include "Attributes.hpp"
#include "UnitFactory.hpp"
#include "GameField.hpp"
#include <vector>
#include <cstddef>

class Base : public IObserver {
private:
    int x;
    int y;
    Health health;
    Armor armor;
    int resources;
    std::size_t maxUnits;
    std::vector<int> ownedUnitIds;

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
};