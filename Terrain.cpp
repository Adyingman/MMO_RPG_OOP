#include "Terrain.hpp"
#include <iostream>
#include <stdexcept>

bool Plain::isPassable(const Unit& /*unit*/) const {
    return true;
}

double Plain::getSpeedMultiplier(const Unit& /*unit*/) const {
    return 1.0;
}

int Plain::getDefenseBonus(const Unit& /*unit*/) const {
    return 0;
}

std::string Plain::getName() const {
    return "Plain";
}



bool Forest::isPassable(const Unit& unit) const {
    if (unit.getCategory() == "Cavalry") {
        return false;
    }
    return true;
}

double Forest::getSpeedMultiplier(const Unit& unit) const {
    if (!isPassable(unit)) {
        return 0.0;
    }
    return 0.8;
}

int Forest::getDefenseBonus(const Unit& unit) const {
    if (!isPassable(unit)) {
        return 0;
    }
    return 5;
}

std::string Forest::getName() const {
    return "Forest";
}



bool Swamp::isPassable(const Unit& /*unit*/) const {
    return true;
}

double Swamp::getSpeedMultiplier(const Unit& /*unit*/) const {
    return 0.5;
}

int Swamp::getDefenseBonus(const Unit& /*unit*/) const {
    return 0;
}

std::string Swamp::getName() const {
    return "Swamp";
}



TerrainProxy::TerrainProxy(const Terrain* terrain, int cellX, int cellY, bool enableLog)
    : realTerrain(terrain), x(cellX), y(cellY), logAccess(enableLog) {
    if (realTerrain == nullptr) {
        throw std::invalid_argument("Error: TerrainProxy requires valid real terrain");
    }
}

bool TerrainProxy::isPassable(const Unit& unit) const {
    bool allowed = realTerrain->isPassable(unit);
    if (logAccess) {
        std::cout << "[TerrainProxy] Unit ID " << unit.getId() << " (" << unit.getCategory()
            << ") check passability at (" << x << ", " << y << ") ["
            << realTerrain->getName() << "] -> " << (allowed ? "ALLOWED" : "DENIED") << "\n";
    }
    return allowed;
}

double TerrainProxy::getSpeedMultiplier(const Unit& unit) const {
    if (!realTerrain->isPassable(unit)) {
        return 0.0;
    }
    return realTerrain->getSpeedMultiplier(unit);
}

int TerrainProxy::getDefenseBonus(const Unit& unit) const {
    if (!realTerrain->isPassable(unit)) {
        return 0;
    }
    return realTerrain->getDefenseBonus(unit);
}

std::string TerrainProxy::getName() const {
    return realTerrain->getName();
}



bool TerrainMap::isInside(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}

TerrainMap::TerrainMap(int w, int h) {
    if (w <= 0 || h <= 0) {
        throw std::invalid_argument("Error: TerrainMap dimensions must be positive");
    }
    width = w;
    height = h;

    auto defaultPlain = std::make_shared<Plain>();
    terrainGrid.resize(height, std::vector<std::shared_ptr<Terrain>>(width, defaultPlain));
    objectGrid.resize(height, std::vector<std::shared_ptr<NeutralObject>>(width, nullptr));
}

int TerrainMap::getWidth() const {
    return width;
}

int TerrainMap::getHeight() const {
    return height;
}

void TerrainMap::setTerrainAt(int x, int y, std::shared_ptr<Terrain> terrain) {
    if (!isInside(x, y)) {
        throw std::out_of_range("Error: terrain coordinates out of map bounds");
    }
    if (!terrain) {
        throw std::invalid_argument("Error: terrain pointer cannot be null");
    }
    terrainGrid[y][x] = std::move(terrain);
}

TerrainProxy TerrainMap::getTerrainAt(int x, int y, bool enableLog) const {
    if (!isInside(x, y)) {
        throw std::out_of_range("Error: query coordinates out of map bounds");
    }
    return TerrainProxy(terrainGrid[y][x].get(), x, y, enableLog);
}

void TerrainMap::setNeutralObjectAt(int x, int y, std::shared_ptr<NeutralObject> obj) {
    if (!isInside(x, y)) {
        throw std::out_of_range("Error: object coordinates out of map bounds");
    }
    objectGrid[y][x] = std::move(obj);
}

NeutralObject* TerrainMap::getNeutralObjectAt(int x, int y) {
    if (!isInside(x, y)) {
        throw std::out_of_range("Error: object coordinates out of map bounds");
    }
    return objectGrid[y][x].get();
}

const NeutralObject* TerrainMap::getNeutralObjectAt(int x, int y) const {
    if (!isInside(x, y)) {
        throw std::out_of_range("Error: object coordinates out of map bounds");
    }
    return objectGrid[y][x].get();
}

void TerrainMap::moveUnitWithTerrain(GameField& field, int fromX, int fromY, int toX, int toY) const {
    if (!isInside(fromX, fromY) || !isInside(toX, toY)) {
        throw std::out_of_range("Error: move coordinates out of map bounds");
    }

    Unit* unit = field.getUnit(fromX, fromY);
    if (unit == nullptr) {
        throw std::runtime_error("Error: no unit at source coordinates");
    }

    if (field.getUnit(toX, toY) != nullptr) {
        throw std::runtime_error("Error: destination cell is already occupied");
    }

    TerrainProxy targetProxy = getTerrainAt(toX, toY, true);
    if (!targetProxy.isPassable(*unit)) {
        throw std::runtime_error("Error: unit category cannot enter " + targetProxy.getName());
    }

    field.moveUnit(fromX, fromY, toX, toY);

    std::cout << "[TerrainMap] Unit ID " << unit->getId() << " moved to (" << toX << ", " << toY
        << ") [" << targetProxy.getName() << "] | Speed x"
        << targetProxy.getSpeedMultiplier(*unit)
        << " | Defense bonus: +" << targetProxy.getDefenseBonus(*unit) << "\n";
}