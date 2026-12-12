#include "GameField.hpp"
#include "UnitFactory.hpp"
#include <iostream>
#include <vector>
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
    std::cout << "=== SCENARIO 1: Factories and Iterator ===\n";
    GameField field(10, 10, 4);

    std::cout << "Iterating over empty field (count = " << field.size() << "):\n";
    for (const Unit& u : field) {
        printUnit(u);
    }
    std::cout << "Empty field iteration finished safely.\n\n";

    std::cout << "Empty field begin() == end(): " << std::boolalpha
        << (field.begin() == field.end()) << "\n";
    int emptyCount = 0;
    for (const Unit& u : field) {
        (void)u;
        emptyCount++;
    }
    std::cout << "Empty field iterations: " << emptyCount << "\n\n";

    InfantryFactory infantryFactory;
    ArcherFactory archerFactory;
    CavalryFactory cavalryFactory;

    field.spawnUnit(infantryFactory, UnitVariant::First, 1, 2); 
    field.spawnUnit(archerFactory, UnitVariant::Second, 4, 5);
    field.spawnUnit(cavalryFactory, UnitVariant::First, 7, 1);

    std::cout << "Units on field after spawning (count = " << field.size() << "):\n";
    for (const Unit& u : field) {
        printUnit(u);
    }
    std::cout << "\n";

    int pairChecks = 0;
    for (const Unit& outerUnit : field) {
        for (const Unit& innerUnit : field) {
            if (outerUnit.getId() != innerUnit.getId()) {
                pairChecks++;
            }
        }
    }
    std::cout << "Nested independent iteration pairs checked: " << pairChecks << "\n\n";



    std::cout << "=== SCENARIO 2: Deep Copy and Move Semantics ===\n";

    GameField copyField = field;

    Unit* copiedUnit = copyField.getUnit(1, 2);
    if (copiedUnit != nullptr) {
        copiedUnit->takeDamage(55);
        copyField.moveUnit(1, 2, 3, 3);
    }

    std::cout << "Original field unit at (1, 2) [must be unchanged]:\n";
    if (const Unit* origUnit = field.getUnit(1, 2)) {
        printUnit(*origUnit);
    }

    std::cout << "Copied field unit moved to (3, 3) and damaged:\n";
    if (const Unit* modUnit = copyField.getUnit(3, 3)) {
        printUnit(*modUnit);
    }

    GameField movedField = std::move(copyField);
    std::cout << "After std::move -> movedField size: " << movedField.size()
        << ", copyField size: " << copyField.size() << "\n\n";

    copyField.spawnUnit(infantryFactory, UnitVariant::First, 0, 0);
    std::cout << "Moved-from field reused safely, new size: " << copyField.size() << "\n\n";

    int targetID = movedField.begin()->getId();
    movedField.removeUnitByID(targetID);
    std::cout << "After removeUnitByID(" << targetID << ") in movedField -> "
        << "movedField size: " << movedField.size()
        << ", original field size: " << field.size() << "\n\n";

    if (const Unit* stillAliveOrig = field.getUnit(1, 2)) {
        std::cout << "Confirmed: original unit with ID " << stillAliveOrig->getId()
            << " is still alive at (" << stillAliveOrig->getX() << ", "
            << stillAliveOrig->getY() << ") with HP "
            << stillAliveOrig->getHealth().getCurrent() << "\n\n";
    }


    std::cout << "=== SCENARIO 3: Error Handling and Safe Removal ===\n";

    try {
        field.spawnUnit(infantryFactory, UnitVariant::Second, -1, 15);
    }
    catch (const std::exception& e) {
        std::cout << "Caught expected error (bounds): " << e.what()
            << " | Field size: " << field.size() << "\n";
    }

    try {
        field.spawnUnit(cavalryFactory, UnitVariant::Second, 1, 2);
    }
    catch (const std::exception& e) {
        std::cout << "Caught expected error (occupied): " << e.what()
            << " | Field size: " << field.size() << "\n";
    }

    field.spawnUnit(archerFactory, UnitVariant::First, 0, 0);
    try {
        field.spawnUnit(infantryFactory, UnitVariant::Second, 9, 9);
    }
    catch (const std::exception& e) {
        std::cout << "Caught expected error (maxUnits): " << e.what()
            << " | Field size: " << field.size() << "\n";
    }

    Unit* target = field.getUnit(0, 0);
    if (target != nullptr) {
        target->takeDamage(500);
    }

    std::vector<int> deadUnitIds;
    for (const Unit& u : field) {
        if (u.getHealth().isZero()) {
            deadUnitIds.push_back(u.getId());
        }
    }

    for (int id : deadUnitIds) {
        field.removeUnitByID(id);
        std::cout << "Safely removed dead unit with ID: " << id << "\n";
    }

    std::cout << "Remaining units after safe removal (count = " << field.size() << "):\n";
    for (const Unit& u : field) {
        printUnit(u);
    }
    std::cout << "\n";

    std::cout << "=== Health Invariant Check ===\n";
    Health testHp(1);
    testHp.decrease(5);
    std::cout << "Health(1) after decrease(5): " << testHp.getCurrent()
        << " (isZero = " << std::boolalpha << testHp.isZero() << ")\n";
    testHp.increase(10);
    std::cout << "Health(1) after increase(10): " << testHp.getCurrent()
        << "/" << testHp.getMax() << "\n";
    try {
        testHp.decrease(-3);
    }
    catch (const std::invalid_argument& e) {
        std::cout << "Caught expected Health error: " << e.what() << "\n";
    }

    std::cout << "\n=== Damage Formula Check ===\n";
    Swordsman dummy(0, 0);
    dummy.takeDamage(10);
    std::cout << "After damage 10 (armor 15): HP = " << dummy.getHealth().getCurrent() << "/120\n";
    dummy.takeDamage(25);
    std::cout << "After damage 25 (armor 15): HP = " << dummy.getHealth().getCurrent() << "/120\n";
    dummy.takeDamage(25);
    std::cout << "After second damage 25: HP = " << dummy.getHealth().getCurrent() << "/120\n";

    std::cout << "\n=== Clone Health Invariant Check ===\n";
    Swordsman origKnight(2, 2);
    origKnight.takeDamage(50);
    std::unique_ptr<Unit> clonedKnight = origKnight.clone();
    clonedKnight->takeDamage(30);
    std::cout << "Original HP: " << origKnight.getHealth().getCurrent()
        << "/" << origKnight.getHealth().getMax()
        << " | Cloned HP: " << clonedKnight->getHealth().getCurrent()
        << "/" << clonedKnight->getHealth().getMax() << "\n";

    std::cout << "Final field size: " << field.size() << "\n";
    return 0;
}