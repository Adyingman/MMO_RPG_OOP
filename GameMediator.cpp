#include "GameMediator.hpp"
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <cctype>

GameMediator::GameMediator(GameField& gameField, TerrainMap& map, Base& base,
    std::shared_ptr<LoggingProxy> logger)
    : field(gameField), terrainMap(map), playerBase(base), logger_(std::move(logger)) {
    if (!logger_) {
        logger_ = std::make_shared<LoggingProxy>();
    }
}

void GameMediator::setLogger(std::shared_ptr<LoggingProxy> logger) {
    if (logger) {
        logger_ = std::move(logger);
    }
}

void GameMediator::writeLog(const std::string& level, const std::string& source, const std::string& msg) const {
    if (logger_) {
        logger_->log(LogEvent(level, source, msg));
    }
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
    if (lower == "cavalry" || lower == "cataphract" || lower == "knight") {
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
        << " (ID=" << (created ? created->getId() : -1) << ") at (" << x << "," << y << ")";

    writeLog("INFO", "BASE", oss.str());
    if (created) {
        std::ostringstream unitLog;
        unitLog << *created << " spawned on field";
        writeLog("INFO", "UNIT:" + created->getType(), unitLog.str());
    }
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

    std::ostringstream unitMsg;
    unitMsg << unit->getType() << " (ID=" << unitID << ") moved from (" << fromX << "," << fromY
        << ") to (" << toX << "," << toY << ")";
    writeLog("INFO", "UNIT:" + unit->getType(), unitMsg.str());

    TerrainProxy cell = terrainMap.getTerrainAt(toX, toY, false);
    writeLog("INFO", "ENV", "Entered terrain " + cell.getName() + " at (" + std::to_string(toX) + "," + std::to_string(toY) + ")");

    return unitMsg.str();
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

    writeLog("INFO", "UNIT:" + attacker->getType(),
        attacker->getType() + " (ID=" + std::to_string(attackerID) + ") attacks " +
        target->getType() + " (ID=" + std::to_string(targetID) + ")");

    int hpBefore = target->getHealth().getCurrent();
    attacker->attackTarget(*target);
    int hpAfter = target->getHealth().getCurrent();
    int dealt = hpBefore - hpAfter;

    std::ostringstream combatMsg;
    combatMsg << "Damage " << dealt << ", " << target->getType() << " (ID=" << targetID
        << ") health " << hpAfter << "/" << target->getHealth().getMax();
    writeLog("INFO", "COMBAT", combatMsg.str());

    if (target->getHealth().isZero()) {
        writeLog("ALERT", "COMBAT", "Unit " + target->getType() + " (ID=" + std::to_string(targetID) + ") destroyed!");
        field.removeUnitByID(targetID);
    }

    return combatMsg.str();
}

std::string GameMediator::damageUnit(int unitID, int rawDamage) {
    Unit* target = findUnitByID(unitID);
    if (target == nullptr) {
        throw std::runtime_error("Error: unit ID " + std::to_string(unitID) + " not found");
    }

    int hpBefore = target->getHealth().getCurrent();
    target->takeDamage(rawDamage);
    int hpAfter = target->getHealth().getCurrent();

    std::ostringstream oss;
    oss << "Direct damage " << (hpBefore - hpAfter) << " to " << target->getType()
        << " (ID=" << unitID << "), health " << hpAfter << "/" << target->getHealth().getMax();
    writeLog("INFO", "COMBAT", oss.str());

    if (target->getHealth().isZero()) {
        writeLog("ALERT", "COMBAT", "Unit " + target->getType() + " (ID=" + std::to_string(unitID) + ") destroyed!");
        field.removeUnitByID(unitID);
    }
    return oss.str();
}

std::string GameMediator::collectResource(int unitID, int x, int y) {
    Unit* unit = findUnitByID(unitID);
    if (unit == nullptr) {
        throw std::runtime_error("Error: unit with ID " + std::to_string(unitID) + " not found");
    }

    NeutralObject* obj = terrainMap.getNeutralObjectAt(x, y);
    if (obj != nullptr) {
        obj->collect(*unit);
        playerBase.addResources(50);

        std::ostringstream envMsg;
        envMsg << "Interacted with " << *obj;
        writeLog("INFO", "ENV", envMsg.str());

        std::ostringstream unitMsg;
        unitMsg << unit->getType() << " (ID=" << unitID << ") gathered resources (+50), base resources: " << playerBase.getResources();
        writeLog("INFO", "UNIT:" + unit->getType(), unitMsg.str());
        return unitMsg.str();
    }

    TerrainProxy cell = terrainMap.getTerrainAt(x, y, false);
    playerBase.addResources(15);
    writeLog("INFO", "ENV", "Resource gathered from terrain " + cell.getName() + " at (" + std::to_string(x) + "," + std::to_string(y) + ")");

    std::ostringstream unitMsg;
    unitMsg << unit->getType() << " (ID=" << unitID << ") gathers resource at " << cell.getName() << ", +15 resources";
    writeLog("INFO", "UNIT:" + unit->getType(), unitMsg.str());
    return unitMsg.str();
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

    int hpBefore = target->getHealth().getCurrent();
    target->heal(25);
    int hpAfter = target->getHealth().getCurrent();

    std::ostringstream oss;
    oss << healer->getType() << " (ID=" << healerID << ") healed " << target->getType()
        << " (ID=" << targetID << ") HP: " << hpBefore << "->" << hpAfter;
    writeLog("INFO", "UNIT:" + healer->getType(), oss.str());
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
    oss << built.getType() << " (ID=" << built.getID() << ") construction completed at ("
        << x << "," << y << ") | " << playerBase;
    writeLog("INFO", "BASE", oss.str());
    return oss.str();
}

std::string GameMediator::research(const std::string& techName) {
    const int researchCost = 80;
    playerBase.research(techName, researchCost);

    std::ostringstream oss;
    oss << "Research '" << techName << "' completed | Remaining resources: " << playerBase.getResources();
    writeLog("INFO", "BASE", oss.str());
    return oss.str();
}

std::string GameMediator::distributeResources(const std::string& resourceType, int buildingId, int amount) {
    playerBase.distributeResources(resourceType, buildingId, amount);

    std::ostringstream oss;
    oss << "Distributed " << amount << " of '" << resourceType << "' to Building ID=" << buildingId;
    writeLog("INFO", "BASE", oss.str());
    return oss.str();
}

std::string GameMediator::produceUnit(const std::string& unitType, int buildingID) {
    const Building* building = playerBase.getBuildingByID(buildingID);
    if (building == nullptr) {
            throw std::runtime_error("Error: building ID " + std::to_string(buildingID) + " not found");
    }
    const int dx[] = { 1, -1, 0, 0, 1, -1, 1, -1 };
    const int dy[] = { 0, 0, 1, -1, 1, -1, -1, 1 };
    int spawnX = -1, spawnY = -1;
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
    playerBase.spendResources(50);
    auto [factory, variant] = resolveUnitSpec(unitType);
    playerBase.createUnit(field, *factory, variant, spawnX, spawnY);
    const Unit* produced = field.getUnit(spawnX, spawnY);
    std::ostringstream oss;
    oss << "Building ID=" << buildingID << " produced " << (produced ? produced->getType() : unitType)
        << " at (" << spawnX << "," << spawnY << ")";
    writeLog("INFO", "BASE", oss.str());
    return oss.str();
}
std::string GameMediator::getStats(const std::string& category) const {
    std::ostringstream oss;
    if (category == "all" || category == "resources") {
        oss << "--- Base & Resources ---\n" << playerBase << "\n";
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
                oss << "  " << u << "\n";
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