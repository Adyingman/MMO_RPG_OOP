#include "Base.hpp"
#include <iostream>
#include <algorithm>
#include <stdexcept>

Base::Base(int posX, int posY, int maxHp, int armVal, int startResources, std::size_t maxBaseUnits)
    : x(posX), y(posY), health(maxHp), armor(armVal), resources(startResources), maxUnits(maxBaseUnits) {
    if (posX < 0 || posY < 0) {
        throw std::invalid_argument("Error: base coordinates cannot be negative");
    }
    if (startResources < 0) {
        throw std::invalid_argument("Error: initial resources cannot be negative");
    }
    if (maxBaseUnits == 0) {
        throw std::invalid_argument("Error: base maxUnits must be positive");
    }
}

int Base::getX() const {
    return x;
}

int Base::getY() const {
    return y;
}

const Health& Base::getHealth() const {
    return health;
}

const Armor& Base::getArmor() const {
    return armor;
}

int Base::getResources() const {
    return resources;
}

std::size_t Base::getMaxUnits() const {
    return maxUnits;
}

std::size_t Base::getActiveUnitCount() const {
    return ownedUnitIds.size();
}

bool Base::hasUnit(int unitId) const {
    return std::find(ownedUnitIds.begin(), ownedUnitIds.end(), unitId) != ownedUnitIds.end();
}

void Base::addResources(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("Error: added resources cannot be negative");
    }
    resources += amount;
}

void Base::spendResources(int amount) {
    if (amount < 0) {
        throw std::invalid_argument("Error: spent resources cannot be negative");
    }
    if (amount > resources) {
        throw std::runtime_error("Error: insufficient base resources");
    }
    resources -= amount;
}

void Base::takeDamage(int rawDamage) {
    int finalDamage = armor.reduceDamage(rawDamage);
    health.decrease(finalDamage);
}

void Base::createUnit(GameField& field, const UnitFactory& factory, UnitVariant variant, int spawnX, int spawnY) {
    if (ownedUnitIds.size() >= maxUnits) {
        throw std::runtime_error("Error: base unit limit reached");
    }

    std::unique_ptr<Unit> newUnit = factory.createUnit(variant, spawnX, spawnY);
    int newUnitId = newUnit->getId();

    field.addUnit(std::move(newUnit), spawnX, spawnY);

    Unit* placedUnit = field.getUnit(spawnX, spawnY);
    if (placedUnit != nullptr) {
        placedUnit->subscribe(this);
    }
    ownedUnitIds.push_back(newUnitId);

    std::cout << "[Base] Created and registered Unit ID " << newUnitId
        << " at (" << spawnX << ", " << spawnY << "). Active units: "
        << ownedUnitIds.size() << "/" << maxUnits << "\n";
}

void Base::removeUnit(int unitId) {
    auto it = std::find(ownedUnitIds.begin(), ownedUnitIds.end(), unitId);
    if (it != ownedUnitIds.end()) {
        ownedUnitIds.erase(it);
    }
}

void Base::detachFromField(GameField& field) {
    for (Unit& unit : field) {
        unit.unsubscribe(this);
    }
    ownedUnitIds.clear();
}

void Base::onUnitEvent(const UnitEvent& event) {
    switch (event.type) {
    case UnitEventType::Created:
        std::cout << "[Base Observer] Unit ID " << event.unitID << " created.\n";
        break;

    case UnitEventType::Damaged:
        if (hasUnit(event.unitID)) {
            std::cout << "[Base Observer] Alert! Owned Unit ID " << event.unitID
                << " took " << event.damage << " damage (" << event.timestamp << ").\n";
        }
        break;

    case UnitEventType::Destroyed:
        if (hasUnit(event.unitID)) {
            removeUnit(event.unitID);
            std::cout << "[Base Observer] Owned Unit ID " << event.unitID
                << " was DESTROYED! Slot freed. Active units: "
                << ownedUnitIds.size() << "/" << maxUnits << "\n";
        }
        break;
    }
}

const Building& Base::buildBuilding(const std::string& type, int buildX, int buildY, int cost) {
    if (buildX < 0 || buildY < 0) {
        throw std::out_of_range("Error: building coordinates out of bounds");
    }
    if (hasBuildingAt(buildX, buildY)) {
        throw std::runtime_error("Error: cell is already occupied by another building");
    }
    spendResources(cost);
    buildings.emplace_back(type, buildX, buildY);
    return buildings.back();
}

const Building* Base::getBuildingByID(int buildingID) const {
    for (const auto& b : buildings) {
        if (b.getID() == buildingID) {
            return &b;
        }
    }
    return nullptr;
}

bool Base::hasBuildingAt(int checkX, int checkY) const {
    for (const auto& b : buildings) {
        if (b.getX() == checkX && b.getY() == checkY) {
            return true;
        }
    }
    return false;
}

const std::vector<Building>& Base::getBuildings() const {
    return buildings;
}

void Base::research(const std::string& techName, int cost) {
    if (techName.empty()) {
        throw std::invalid_argument("Error: research name cannot be empty");
    }
    if (hasResearch(techName)) {
        throw std::runtime_error("Error: research already completed: " + techName);
    }
    spendResources(cost);
    completedResearches.insert(techName);
}

bool Base::hasResearch(const std::string& techName) const {
    return completedResearches.find(techName) != completedResearches.end();
}

const std::set<std::string>& Base::getResearches() const {
    return completedResearches;
}

void Base::distributeResources(const std::string& resourceType, int buildingID, int amount) {
    if (resourceType.empty()) {
        throw std::invalid_argument("Error: resource type cannot be empty");
    }
    const Building* target = getBuildingByID(buildingID);
    if (target == nullptr) {
        throw std::runtime_error("Error: target building ID not found");
    }
    spendResources(amount);
}

const std::vector<int>& Base::getOwnedUnitIDs() const {
    return ownedUnitIds;
}

void Base::restoreState(int posX, int posY, int currentHp, int res,
    const std::vector<int>& unitIDs,
    const std::vector<Building>& restoredBuildings,
    const std::set<std::string>& restoredResearches) {
    x = posX;
    y = posY;
    health.decrease(health.getMax());
    health.increase(currentHp);
    resources = res;
    ownedUnitIds = unitIDs;
    buildings = restoredBuildings;
    completedResearches = restoredResearches;
}




std::ostream& operator<<(std::ostream& os, const Base& base) {
    os << "Base (Pos=(" << base.getX() << "," << base.getY() << ")"
        << ", HP=" << base.getHealth().getCurrent() << "/" << base.getHealth().getMax()
        << ", Res=" << base.getResources()
        << ", Units=" << base.getActiveUnitCount() << "/" << base.getMaxUnits() << ")";
    return os;
}