#pragma once 

#include "Unit.hpp"
#include "GameField.hpp"
#include <string>
#include <vector>
#include <memory>

class NeutralObject;

class Terrain {
public:
    virtual ~Terrain() = default;

    virtual bool isPassable(const Unit& unit) const = 0;
    virtual double getSpeedMultiplier(const Unit& unit) const = 0;
    virtual int getDefenseBonus(const Unit& unit) const = 0;
    virtual std::string getName() const = 0;
};



class Plain : public Terrain {
public:
    bool isPassable(const Unit& unit) const override;
    double getSpeedMultiplier(const Unit& unit) const override;
    int getDefenseBonus(const Unit& unit) const override;
    std::string getName() const override;
};

class Forest : public Terrain {
public:
    bool isPassable(const Unit& unit) const override;
    double getSpeedMultiplier(const Unit& unit) const override;
    int getDefenseBonus(const Unit& unit) const override;
    std::string getName() const override;
};

class Swamp : public Terrain {
public:
    bool isPassable(const Unit& unit) const override;
    double getSpeedMultiplier(const Unit& unit) const override;
    int getDefenseBonus(const Unit& unit) const override;
    std::string getName() const override;
};



class TerrainProxy : public Terrain {
private:
    const Terrain* realTerrain;
    int x;
    int y;
    mutable bool logAccess;

public:
    TerrainProxy(const Terrain* terrain, int cellX, int cellY, bool enableLog = true);

    bool isPassable(const Unit& unit) const override;
    double getSpeedMultiplier(const Unit& unit) const override;
    int getDefenseBonus(const Unit& unit) const override;
    std::string getName() const override;
};

class TerrainMap {
private:
    int width;
    int height;
    std::vector<std::vector<std::shared_ptr<Terrain>>> terrainGrid;
    std::vector<std::vector<std::shared_ptr<NeutralObject>>> objectGrid;

    bool isInside(int x, int y) const;

public:
    TerrainMap(int w, int h);

    int getWidth() const;
    int getHeight() const;

    void setTerrainAt(int x, int y, std::shared_ptr<Terrain> terrain);
    TerrainProxy getTerrainAt(int x, int y, bool enableLog = true) const;

    void setNeutralObjectAt(int x, int y, std::shared_ptr<NeutralObject> obj);
    NeutralObject* getNeutralObjectAt(int x, int y);
    const NeutralObject* getNeutralObjectAt(int x, int y) const;

    void moveUnitWithTerrain(GameField& field, int fromX, int fromY, int toX, int toY) const;
};