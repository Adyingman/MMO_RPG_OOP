#pragma once 

#include "Unit.hpp"
#include "UnitFactory.hpp"
#include <vector>
#include <memory>
#include <cstddef>

class GameField {
private:
    int width;
    int height;
    std::size_t maxUnits;
    std::vector<std::unique_ptr<Unit>> units;

    bool isInside(int x, int y) const;
    bool isOccupied(int x, int y) const;

public:
    GameField(int w, int h, std::size_t maxU);
    ~GameField() = default;

    GameField(const GameField& other);
    GameField& operator=(const GameField& other);
    GameField(GameField&& other) noexcept = default;
    GameField& operator=(GameField&& other) noexcept = default;

    void addUnit(std::unique_ptr<Unit> unit, int x, int y);
    void spawnUnit(const UnitFactory& factory, UnitVariant variant, int x, int y);
    void moveUnit(int fromX, int fromY, int toX, int toY);
    void removeUnit(int x, int y);
    void removeUnitByID(int id);

    Unit* getUnit(int x, int y);
    const Unit* getUnit(int x, int y) const;
    int getWidth() const;
    int getHeight() const;
    std::size_t getMaxUnits() const;
    std::size_t size() const;
    bool empty() const;
    void clear();

    void clearAll();

    class Iterator {
    private:
        std::vector<std::unique_ptr<Unit>>::iterator it;
    public:
        explicit Iterator(std::vector<std::unique_ptr<Unit>>::iterator iter);
        Unit& operator*() const;
        Unit* operator->() const;
        Iterator& operator++();
        bool operator==(const Iterator& other) const;
        bool operator!=(const Iterator& other) const;
    };

    class ConstIterator {
    private:
        std::vector<std::unique_ptr<Unit>>::const_iterator it;
    public:
        explicit ConstIterator(std::vector<std::unique_ptr<Unit>>::const_iterator iter);
        const Unit& operator*() const;
        const Unit* operator->() const;
        ConstIterator& operator++();
        bool operator==(const ConstIterator& other) const;
        bool operator!=(const ConstIterator& other) const;
    };

    Iterator begin();
    Iterator end();
    ConstIterator begin() const;
    ConstIterator end() const;
};