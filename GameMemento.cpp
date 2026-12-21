#include "GameMemento.hpp"

GameMemento::GameMemento(std::vector<UnitData> units,
    BaseData base,
    MapData map,
    std::vector<NeutralObjectData> objects,
    GameProgressData progress,
    int ver,
    uint32_t crc)
    : unitsData_(std::move(units)),
    baseData_(std::move(base)),
    mapData_(std::move(map)),
    neutralObjectsData_(std::move(objects)),
    gameProgressData_(std::move(progress)),
    version_(ver),
    checksum_(crc) {
}

const std::vector<UnitData>& GameMemento::getUnitsData() const {
    return unitsData_;
}

const BaseData& GameMemento::getBaseData() const {
    return baseData_;
}

const MapData& GameMemento::getMapData() const {
    return mapData_;
}

const std::vector<NeutralObjectData>& GameMemento::getNeutralObjectsData() const {
    return neutralObjectsData_;
}

const GameProgressData& GameMemento::getGameProgressData() const {
    return gameProgressData_;
}

int GameMemento::getVersion() const {
    return version_;
}

uint32_t GameMemento::getChecksum() const {
    return checksum_;
}

void GameMemento::setChecksum(uint32_t crc) {
    checksum_ = crc;
}

uint32_t GameMemento::calculateCRC32(const std::string& data) {
    uint32_t crc = 0xFFFFFFFFu;
    for (unsigned char byte : data) {
        crc ^= byte;
        for (int bit = 0; bit < 8; ++bit) {
            if (crc & 1u) {
                crc = (crc >> 1) ^ 0xEDB88320u;
            }
            else {
                crc >>= 1;
            }
        }
    }
    return ~crc;
}