#pragma once

#include <string>
#include <vector>
#include <cstdint>

struct UnitData {
    int id = 0;
    std::string type;
    int currentHp = 0;
    int maxHp = 0;
    int armor = 0;
    int attack = 0;
    int x = 0;
    int y = 0;
    std::string state = "active";
};



struct BuildingData {
    int id = 0;
    std::string type;
    int x = 0;
    int y = 0;
    int level = 1;
};

struct BaseData {
    int x = 0;
    int y = 0;
    int currentHp = 0;
    int maxHp = 0;
    int armor = 0;
    int resources = 0;
    std::size_t maxUnits = 0;
    std::vector<int> ownedUnitIDs;
    std::vector<BuildingData> buildings;
    std::vector<std::string> completedResearches;
};

struct MapData {
    int width = 0;
    int height = 0;
    // Коды ландшафта: 0 = Plain, 1 = Forest, 2 = Swamp
    std::vector<std::vector<int>> terrainTypes;
};

struct NeutralObjectData {
    std::string type; // "TreasureChest", "Trap", "Altar", "EnergySource"
    int x = 0;
    int y = 0;
    bool isUsed = false;
    int paramValue = 0; // золото/урон/лечение
};

struct GameProgressData {
    int turnNumber = 1;
    std::string activeMission = "Skirmish";
    std::vector<std::string> productionQueue;
};



class GameMemento {
private:
    std::vector<UnitData> unitsData_;
    BaseData baseData_;
    MapData mapData_;
    std::vector<NeutralObjectData> neutralObjectsData_;
    GameProgressData gameProgressData_;
    int version_;
    uint32_t checksum_;

public:
    GameMemento(std::vector<UnitData> units,
        BaseData base,
        MapData map,
        std::vector<NeutralObjectData> objects,
        GameProgressData progress,
        int ver = 1,
        uint32_t crc = 0);

    const std::vector<UnitData>& getUnitsData() const;
    const BaseData& getBaseData() const;
    const MapData& getMapData() const;
    const std::vector<NeutralObjectData>& getNeutralObjectsData() const;
    const GameProgressData& getGameProgressData() const;
    int getVersion() const;
    uint32_t getChecksum() const;
    void setChecksum(uint32_t crc);

    static uint32_t calculateCRC32(const std::string& data);
};