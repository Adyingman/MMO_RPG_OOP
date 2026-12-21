#include "GameField.hpp"
#include <stdexcept>
#include <algorithm>
#include <utility>

bool GameField::isInside(int x, int y) const {
    return x >= 0 && x < width && y >= 0 && y < height;
}

bool GameField::isOccupied(int x, int y) const {
    return getUnit(x, y) != nullptr;
}



GameField::GameField(int w, int h, std::size_t maxU) {
    if (w <= 0 || h <= 0) {
        throw std::invalid_argument("Error: field dimensions must be positive");
    }
    if (maxU == 0) {
        throw std::invalid_argument("Error: maxUnits must be positive");
    }
    width = w;
    height = h;
    maxUnits = maxU;
}

GameField::GameField(const GameField& other)
    : width(other.width), height(other.height), maxUnits(other.maxUnits) {
    units.reserve(other.units.size());
    for (const auto& u : other.units) {
        units.push_back(u->clone());
    }
}

GameField& GameField::operator=(const GameField& other) {
    if (this != &other) {
        GameField temp(other);
        std::swap(width, temp.width);
        std::swap(height, temp.height);
        std::swap(maxUnits, temp.maxUnits);
        std::swap(units, temp.units);
    }
    return *this;
}



void GameField::addUnit(std::unique_ptr<Unit> unit, int x, int y) {
    if (!unit) {
        throw std::invalid_argument("Error: cannot add null unit");
    }
    if (!isInside(x, y)) {
        throw std::out_of_range("Error: coordinates are out of field bounds");
    }
    if (units.size() >= maxUnits) {
        throw std::runtime_error("Error: max units limit reached");
    }
    if (isOccupied(x, y)) {
        throw std::runtime_error("Error: target cell is already occupied");
    }

    unit->setPosition(x, y);
    units.push_back(std::move(unit));
}

void GameField::spawnUnit(const UnitFactory& factory, UnitVariant variant, int x, int y) {
    auto unit = factory.createUnit(variant, x, y);
    addUnit(std::move(unit), x, y);
}

void GameField::moveUnit(int fromX, int fromY, int toX, int toY) {
    if (!isInside(fromX, fromY) || !isInside(toX, toY)) {
        throw std::out_of_range("Error: move coordinates are out of field bounds");
    }
    Unit* unit = getUnit(fromX, fromY);
    if (!unit) {
        throw std::runtime_error("Error: no unit at source coordinates");
    }
    if (fromX == toX && fromY == toY) {
        return;
    }
    if (isOccupied(toX, toY)) {
        throw std::runtime_error("Error: destination cell is already occupied");
    }

    unit->setPosition(toX, toY);
}

void GameField::removeUnit(int x, int y) {
    auto it = std::find_if(units.begin(), units.end(), [x, y](const std::unique_ptr<Unit>& u) {
        return u->getX() == x && u->getY() == y;
        });

    if (it == units.end()) {
        throw std::runtime_error("Error: no unit found at given coordinates");
    }
    units.erase(it);
}

void GameField::removeUnitByID(int id) {
    auto it = std::find_if(units.begin(), units.end(), [id](const std::unique_ptr<Unit>& u) {
        return u->getId() == id;
        });

    if (it == units.end()) {
        throw std::runtime_error("Error: no unit found with given ID");
    }
    units.erase(it);
}



Unit* GameField::getUnit(int x, int y) {
    for (auto& u : units) {
        if (u->getX() == x && u->getY() == y) {
            return u.get();
        }
    }
    return nullptr;
}

const Unit* GameField::getUnit(int x, int y) const {
    for (const auto& u : units) {
        if (u->getX() == x && u->getY() == y) {
            return u.get();
        }
    }
    return nullptr;
}

int GameField::getWidth() const {
    return width;
}

int GameField::getHeight() const {
    return height;
}

std::size_t GameField::getMaxUnits() const {
    return maxUnits;
}

std::size_t GameField::size() const {
    return units.size();
}

bool GameField::empty() const {
    return units.empty();
}

void GameField::clear() {
    units.clear();
}

void GameField::clearAll() {
    units.clear();
}



GameField::Iterator::Iterator(std::vector<std::unique_ptr<Unit>>::iterator iter)
    : it(iter) {
}

Unit& GameField::Iterator::operator*() const {
    return **it;
}

Unit* GameField::Iterator::operator->() const {
    return it->get();
}

GameField::Iterator& GameField::Iterator::operator++() {
    ++it;
    return *this;
}

bool GameField::Iterator::operator==(const Iterator& other) const {
    return it == other.it;
}

bool GameField::Iterator::operator!=(const Iterator& other) const {
    return it != other.it;
}



GameField::ConstIterator::ConstIterator(std::vector<std::unique_ptr<Unit>>::const_iterator iter)
    : it(iter) {
}

const Unit& GameField::ConstIterator::operator*() const {
    return **it;
}

const Unit* GameField::ConstIterator::operator->() const {
    return it->get();
}

GameField::ConstIterator& GameField::ConstIterator::operator++() {
    ++it;
    return *this;
}

bool GameField::ConstIterator::operator==(const ConstIterator& other) const {
    return it == other.it;
}

bool GameField::ConstIterator::operator!=(const ConstIterator& other) const {
    return it != other.it;
}



GameField::Iterator GameField::begin() {
    return Iterator(units.begin());
}

GameField::Iterator GameField::end() {
    return Iterator(units.end());
}

GameField::ConstIterator GameField::begin() const {
    return ConstIterator(units.begin());
}

GameField::ConstIterator GameField::end() const {
    return ConstIterator(units.end());
}