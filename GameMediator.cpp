#include "GameMediator.hpp"
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <cctype>

GameMediator::GameMediator(GameField& gameField, TerrainMap& map, Base& base)
    : field(gameField), terrainMap(map), playerBase(base) {
}

Unit* GameMediator::findUnitByID(int unitID) {
    for (Unit& u : field) {
        if (u.getId() == unitID) {
            return &u;
        }
    }
    return nullptr;
}

const Unit* GameMediator::findUnitByID(int unitID) const {
    for (const Unit& u : field) {
        if (u.getId() == unitID) {
            return &u;
        }
    }
    return nullptr;
}

std::pair<const UnitFactory*, UnitVariant> GameMediator::resolveUnitSpec(const std::string& unitTypeStr) const {
    std::string lower = unitTypeStr;
    std::transform(lower.begin(), lower.end(), lower.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    if (lower == "infantry" || lower == "swordsman") {
        return { &infantryFactory, UnitVariant::First };
    }
    if (lower == "spearman") {
        return { &infantryFactory, UnitVariant::Second };
    }
    if (lower == "archer" || lower == "lightarcher") {
        return { &archerFactory, UnitVariant::First };
    }
    if (lower == "heavyarcher") {
        return { &archerFactory, UnitVariant::Second };
    }
    if (lower == "cavalry" || lower == "cataphract") {
        return { &cavalryFactory, UnitVariant::First };
    }
    if (lower == "horsearcher") {
        return { &cavalryFactory, UnitVariant::Second };
    }

    throw std::invalid_argument("Error: unknown unit type '" + unitTypeStr + "'");
}

std::string GameMediator::createUnit(const std::string& unitType, int x, int y) {
    if (playerBase.hasBuildingAt(x, y)) {
        throw std::runtime_error("Error: cell is occupied by a building");
    }

    auto [factory, variant] = resolveUnitSpec(unitType);
    playerBase.createUnit(field, *factory, variant, x, y);

    const Unit* created = field.getUnit(x, y);
    std::ostringstream oss;
    oss << "Created " << (created ? created->getType() : unitType)
        << " (ID: " << (created ? created->getId() : -1) << ") at (" << x << ", " << y << ")";
    return oss.str();
}

std::string GameMediator::moveUnit(int unitID, int toX, int toY) {
    Unit* unit = findUnitByID(unitID);
    if (unit == nullptr) {
        throw std::runtime_error("Error: unit with ID " + std::to_string(unitID) + " not found");
    }
    if (playerBase.hasBuildingAt(toX, toY)) {
        throw std::runtime_error("Error: destination cell is occupied by a building");
    }

    int fromX = unit->getX();
    int fromY = unit->getY();

    terrainMap.moveUnitWithTerrain(field, fromX, fromY, toX, toY);

    std::ostringstream oss;
    oss << "Moved unit ID " << unitID << " from (" << fromX << ", " << fromY
        << ") to (" << toX << ", " << toY << ")";
    return oss.str();
}

std::string GameMediator::attack(int attackerID, int targetID) {
    Unit* attacker = findUnitByID(attackerID);
    if (attacker == nullptr) {
        throw std::runtime_error("Error: attacker unit ID " + std::to_string(attackerID) + " not found");
    }
    Unit* target = findUnitByID(targetID);
    if (target == nullptr) {
        throw std::runtime_error("Error: target unit ID " + std::to_string(targetID) + " not found");
    }

    int hpBefore = target->getHealth().getCurrent();
    attacker->attackTarget(*target);
    int hpAfter = target->getHealth().getCurrent();

    std::ostringstream oss;
    oss << "Unit ID " << attackerID << " (" << attacker->getType() << ") attacked Unit ID "
        << targetID << " (" << target->getType() << ") | Target HP: " << hpBefore << " -> " << hpAfter;

    if (target->getHealth().isZero()) {
        field.removeUnitByID(targetID);
        oss << " [DESTROYED & REMOVED]";
    }
    return oss.str();
}

std::string GameMediator::collectResource(int unitID, int x, int y) {
    Unit* unit = findUnitByID(unitID);
    if (unit == nullptr) {
        throw std::runtime_error("Error: unit with ID " + std::to_string(unitID) + " not found");
    }

    NeutralObject* obj = terrainMap.getNeutralObjectAt(x, y);
    if (obj == nullptr) {
        throw std::runtime_error("Error: no neutral object at (" + std::to_string(x) + ", " + std::to_string(y) + ")");
    }

    obj->collect(*unit);
    playerBase.addResources(50);

    std::ostringstream oss;
    oss << "Unit ID " << unitID << " interacted with " << obj->getName()
        << " at (" << x << ", " << y << ") | Base resources: " << playerBase.getResources();
    return oss.str();
}

std::string GameMediator::heal(int healerID, int targetID) {
    Unit* healer = findUnitByID(healerID);
    if (healer == nullptr) {
        throw std::runtime_error("Error: healer unit ID " + std::to_string(healerID) + " not found");
    }
    Unit* target = findUnitByID(targetID);
    if (target == nullptr) {
        throw std::runtime_error("Error: target unit ID " + std::to_string(targetID) + " not found");
    }
    if (healer->getHealth().isZero() || target->getHealth().isZero()) {
        throw std::runtime_error("Error: dead unit cannot heal or be healed");
    }

    int hpBefore = target->getHealth().getCurrent();
    target->heal(25);
    int hpAfter = target->getHealth().getCurrent();

    std::ostringstream oss;
    oss << "Unit ID " << healerID << " healed Unit ID " << targetID
        << " | HP: " << hpBefore << " -> " << hpAfter << "/" << target->getHealth().getMax();
    return oss.str();
}

std::string GameMediator::buildBuilding(const std::string& buildingType, int x, int y) {
    if (x < 0 || x >= field.getWidth() || y < 0 || y >= field.getHeight()) {
        throw std::out_of_range("Error: building coordinates out of field bounds");
    }
    if (field.getUnit(x, y) != nullptr) {
        throw std::runtime_error("Error: cannot build on cell occupied by a unit");
    }

    const int buildCost = 100;
    const Building& built = playerBase.buildBuilding(buildingType, x, y, buildCost);

    std::ostringstream oss;
    oss << "Built " << built.getType() << " (Building ID: " << built.getID()
        << ") at (" << x << ", " << y << ") for " << buildCost
        << " resources | Remaining resources: " << playerBase.getResources();
    return oss.str();
}

std::string GameMediator::research(const std::string& techName) {
    const int researchCost = 80;
    playerBase.research(techName, researchCost);

    std::ostringstream oss;
    oss << "Completed research '" << techName << "' for " << researchCost
        << " resources | Remaining resources: " << playerBase.getResources();
    return oss.str();
}

std::string GameMediator::distributeResources(const std::string& resourceType, int buildingId, int amount) {
    playerBase.distributeResources(resourceType, buildingId, amount);

    std::ostringstream oss;
    oss << "Distributed " << amount << " of '" << resourceType << "' to Building ID "
        << buildingId << " | Remaining base resources: " << playerBase.getResources();
    return oss.str();
}

std::string GameMediator::produceUnit(const std::string& unitType, int buildingID) {
    const Building* building = playerBase.getBuildingByID(buildingID);
    if (building == nullptr) {
        throw std::runtime_error("Error: building ID " + std::to_string(buildingID) + " not found");
    }

    // Ищем свободную соседнюю клетку вокруг здания для спавна юнита
    const int dx[] = { 1, -1, 0, 0, 1, -1, 1, -1 };
    const int dy[] = { 0, 0, 1, -1, 1, -1, -1, 1 };

    int spawnX = -1;
    int spawnY = -1;
    for (int i = 0; i < 8; ++i) {
        int nx = building->getX() + dx[i];
        int ny = building->getY() + dy[i];
        if (nx >= 0 && nx < field.getWidth() && ny >= 0 && ny < field.getHeight() &&
            field.getUnit(nx, ny) == nullptr && !playerBase.hasBuildingAt(nx, ny)) {
            spawnX = nx;
            spawnY = ny;
            break;
        }
    }

    if (spawnX == -1) {
        throw std::runtime_error("Error: no free adjacent cell near building ID " + std::to_string(buildingID));
    }

    const int productionCost = 50;
    playerBase.spendResources(productionCost);

    auto [factory, variant] = resolveUnitSpec(unitType);
    playerBase.createUnit(field, *factory, variant, spawnX, spawnY);

    const Unit* produced = field.getUnit(spawnX, spawnY);
    std::ostringstream oss;
    oss << "Building ID " << buildingID << " (" << building->getType() << ") produced "
        << (produced ? produced->getType() : unitType) << " (ID: " << (produced ? produced->getId() : -1)
        << ") at (" << spawnX << ", " << spawnY << ") | Remaining resources: " << playerBase.getResources();
    return oss.str();
}

std::string GameMediator::getStats(const std::string& category) const {
    std::ostringstream oss;

    if (category == "all" || category == "resources") {
        oss << "--- Base & Resources ---\n"
            << "Base HP: " << playerBase.getHealth().getCurrent() << "/" << playerBase.getHealth().getMax()
            << " | Resources: " << playerBase.getResources()
            << " | Active units: " << playerBase.getActiveUnitCount() << "/" << playerBase.getMaxUnits() << "\n";

        oss << "Completed researches (" << playerBase.getResearches().size() << "): ";
        if (playerBase.getResearches().empty()) {
            oss << "none";
        }
        else {
            for (const auto& tech : playerBase.getResearches()) {
                oss << tech << " ";
            }
        }
        oss << "\n";
    }

    if (category == "all" || category == "units") {
        oss << "--- Units on Field (" << field.size() << ") ---\n";
        if (field.empty()) {
            oss << "  (no units)\n";
        }
        else {
            for (const Unit& u : field) {
                oss << "  [ID: " << u.getId() << "] " << u.getCategory() << " -> " << u.getType()
                    << " | Pos: (" << u.getX() << ", " << u.getY() << ")"
                    << " | HP: " << u.getHealth().getCurrent() << "/" << u.getHealth().getMax()
                    << " | Armor: " << u.getArmor().getValue()
                    << " | Atk: " << u.getAttack().getValue() << "\n";
            }
        }
    }
    if (category == "all" || category == "buildings") {
        const auto& buildings = playerBase.getBuildings();
        oss << "--- Base Buildings (" << buildings.size() << ") ---\n";
        if (buildings.empty()) {
            oss << "  (no buildings)\n";
        }
        else {
            for (const auto& b : buildings) {
                oss << "  [Building ID: " << b.getID() << "] " << b.getType()
                    << " (Lvl " << b.getLevel() << ") at (" << b.getX() << ", " << b.getY() << ")\n";
            }
        }
    }
    return oss.str();
}