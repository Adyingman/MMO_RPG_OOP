#include "Building.hpp"
#include <stdexcept>

Building::Building(const std::string& buildingType, int posX, int posY)
    : id(nextId++), type(buildingType), x(posX), y(posY), level(1) {
    if (buildingType.empty()) {
        throw std::invalid_argument("Error: building type cannot be empty");
    }
    if (posX < 0 || posY < 0) {
        throw std::invalid_argument("Error: building coordinates cannot be negative");
    }
}

int Building::getID() const {
    return id;
}

const std::string& Building::getType() const {
    return type;
}

int Building::getX() const {
    return x;
}

int Building::getY() const {
    return y;
}

int Building::getLevel() const {
    return level;
}

void Building::upgrade() {
    level++;
}