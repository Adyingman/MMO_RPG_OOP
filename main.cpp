#include "GameField.hpp"
#include "UnitFactory.hpp"
#include "Terrain.hpp"
#include "NeutralObject.hpp"
#include "Base.hpp"
#include <iostream>
#include <vector>
#include <memory>
#include <stdexcept>

void printUnit(const Unit& u) {
    std::cout << "  [ID: " << u.getId() << "] "
        << u.getCategory() << " -> " << u.getType()
        << " | Pos: (" << u.getX() << ", " << u.getY() << ")"
        << " | HP: " << u.getHealth().getCurrent() << "/" << u.getHealth().getMax()
        << " | Armor: " << u.getArmor().getValue()
        << " | Attack: " << u.getAttack().getValue() << "\n";
}

int main() {
    std::cout << "=== SCENARIO 1: Base Creation & Unit Spawning ===\n";
    GameField field(10, 10, 10);
    Base playerBase(0, 0, 500, 20, 300, 3);

    InfantryFactory infantryFactory;
    ArcherFactory archerFactory;
    CavalryFactory cavalryFactory;

    playerBase.createUnit(field, infantryFactory, UnitVariant::First, 1, 1);  // Swordsman (ID 1)
    playerBase.createUnit(field, archerFactory, UnitVariant::Second, 2, 1);   // HeavyArcher (ID 2)
    playerBase.createUnit(field, cavalryFactory, UnitVariant::First, 1, 2);   // Cataphract (ID 3)

    try {
        playerBase.createUnit(field, infantryFactory, UnitVariant::Second, 3, 3);
    }
    catch (const std::exception& e) {
        std::cout << "Caught expected base limit error: " << e.what()
            << " | Base active units: " << playerBase.getActiveUnitCount() << "\n";
    }

    Base secondBase(9, 9, 500, 20, 300, 2);
    try {
        secondBase.createUnit(field, infantryFactory, UnitVariant::Second, 1, 1);
    }
    catch (const std::exception& e) {
        std::cout << "Caught expected occupied cell error: " << e.what()
            << " | SecondBase active units (must be 0): " << secondBase.getActiveUnitCount() << "\n";
    }
    std::cout << "\n";



    std::cout << "=== SCENARIO 2: Terrain & TerrainProxy Movement ===\n";
    TerrainMap map(10, 10);
    map.setTerrainAt(2, 2, std::make_shared<Forest>());
    map.setTerrainAt(3, 1, std::make_shared<Swamp>());

    map.moveUnitWithTerrain(field, 1, 1, 2, 2);

    map.moveUnitWithTerrain(field, 2, 1, 3, 1);

    TerrainProxy forestProxy = map.getTerrainAt(2, 2, false);
    if (const Unit* swordsman = field.getUnit(2, 2)) {
        std::cout << "Repeated query check on Forest (2, 2): Defense bonus = +"
            << forestProxy.getDefenseBonus(*swordsman) << " (no stacking)\n";
    }

    try {
        map.moveUnitWithTerrain(field, 1, 2, 2, 2);
    }
    catch (const std::exception& e) {
        std::cout << "Caught expected terrain restriction: " << e.what() << "\n";
        if (const Unit* cav = field.getUnit(1, 2)) {
            std::cout << "Confirmed: Cataphract stayed at (" << cav->getX() << ", " << cav->getY() << ")\n";
        }
    }
    std::cout << "\n";



    std::cout << "=== SCENARIO 3: Neutral Objects, Strategy & Operators ===\n";
    auto chest = std::make_shared<TreasureChest>(4, 4, 150);
    auto trap = std::make_shared<Trap>(5, 5, 45);
    auto altar = std::make_shared<Altar>(6, 6);
    auto energy = std::make_shared<EnergySource>(7, 7, 40);

    map.setNeutralObjectAt(4, 4, chest);
    map.setNeutralObjectAt(5, 5, trap);
    map.setNeutralObjectAt(6, 6, altar);
    map.setNeutralObjectAt(7, 7, energy);

    Unit* swordsman = field.getUnit(2, 2);
    Unit* archer = field.getUnit(3, 1);
    Unit* cavalry = field.getUnit(1, 2);

    if (swordsman && archer && cavalry) {
        chest->collect(*swordsman);
        chest->collect(*swordsman); // Повторный вызов на пустом сундуке

        *swordsman -= *trap;
        std::cout << "  Swordsman HP after 1st trap trigger: " << swordsman->getHealth().getCurrent() << "\n";
        *swordsman -= *trap; // Повторное срабатывание многоразовой ловушки
        std::cout << "  Swordsman HP after 2nd trap trigger: " << swordsman->getHealth().getCurrent() << "\n";

        *archer -= *trap;
        *cavalry -= *trap;
        *archer -= *trap;
        *cavalry -= *trap;

        altar->empower(*swordsman); // Применит InfantryBuffStrategy (+25 HP)
        *archer += *altar;          // Применит ArcherBuffStrategy (+35 HP) через оператор +=
        altar->empower(*cavalry);   // Применит CavalryBuffStrategy (+15 HP)

        *swordsman += *energy;
        printUnit(*swordsman);
    }
    std::cout << "\n";



    std::cout << "=== SCENARIO 4: Unit Combat & Base Observer Notification ===\n";
    secondBase.createUnit(field, cavalryFactory, UnitVariant::Second, 4, 1); // HorseArcher
    Unit* enemyHorseArcher = field.getUnit(4, 1);

    if (enemyHorseArcher && archer) {
        while (!archer->getHealth().isZero()) {
            enemyHorseArcher->attackTarget(*archer);
        }

        archer->takeDamage(50);
        std::cout << "Base active units after archer death (must be 2/3): "
            << playerBase.getActiveUnitCount() << "/" << playerBase.getMaxUnits() << "\n";

        field.removeUnitByID(archer->getId());
    }
    std::cout << "\n";



    std::cout << "=== SCENARIO 5: Deep Copy & Non-Duplicated Subscriptions ===\n";
    GameField snapshotField = field;
    if (Unit* clonedSwordsman = snapshotField.getUnit(2, 2)) {
        clonedSwordsman->takeDamage(500);
        std::cout << "Cloned unit killed in snapshotField. Original Base active units (still 2/3): "
            << playerBase.getActiveUnitCount() << "/" << playerBase.getMaxUnits() << "\n";
    }

    playerBase.detachFromField(field);
    secondBase.detachFromField(field);

    std::cout << "All Lab 2 scenarios completed successfully!\n";
    return 0;
}