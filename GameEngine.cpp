#include "GameEngine.hpp"
#include <stdexcept>
#include <algorithm>

GameEngine::GameEngine(GameField& field, TerrainMap& terrainMap, Base& base)
    : field_(field), terrainMap_(terrainMap), playerBase_(base) {
}

void GameEngine::advanceTurn() {
    progress_.turnNumber++;
}

const GameProgressData& GameEngine::getProgress() const {
    return progress_;
}

std::unique_ptr<Unit> GameEngine::createUnitInstance(const std::string& type, int x, int y) const {
    if (type == "Swordsman")   return infantryFactory_.createUnit(UnitVariant::First, x, y);
    if (type == "Spearman")    return infantryFactory_.createUnit(UnitVariant::Second, x, y);
    if (type == "LightArcher") return archerFactory_.createUnit(UnitVariant::First, x, y);
    if (type == "HeavyArcher") return archerFactory_.createUnit(UnitVariant::Second, x, y);
    if (type == "Cataphract")  return cavalryFactory_.createUnit(UnitVariant::First, x, y);
    if (type == "HorseArcher") return cavalryFactory_.createUnit(UnitVariant::Second, x, y);
    throw std::runtime_error("Error: unknown unit type in save file: '" + type + "'");
}

GameMemento GameEngine::createMemento() const {
    std::vector<UnitData> units;
    for (const Unit& u : field_) {
        UnitData ud;
        ud.id = u.getId();
        ud.type = u.getType();
        ud.currentHp = u.getHealth().getCurrent();
        ud.maxHp = u.getHealth().getMax();
        ud.armor = u.getArmor().getValue();
        ud.attack = u.getAttack().getValue();
        ud.x = u.getX();
        ud.y = u.getY();
        ud.state = u.getHealth().isZero() ? "destroyed" : "active";
        units.push_back(ud);
    }



    BaseData bd;
    bd.x = playerBase_.getX();
    bd.y = playerBase_.getY();
    bd.currentHp = playerBase_.getHealth().getCurrent();
    bd.maxHp = playerBase_.getHealth().getMax();
    bd.armor = playerBase_.getArmor().getValue();
    bd.resources = playerBase_.getResources();
    bd.maxUnits = playerBase_.getMaxUnits();
    bd.ownedUnitIDs = playerBase_.getOwnedUnitIDs();

    for (const auto& b : playerBase_.getBuildings()) {
        bd.buildings.push_back({ b.getID(), b.getType(), b.getX(), b.getY(), b.getLevel() });
    }
    for (const auto& tech : playerBase_.getResearches()) {
        bd.completedResearches.push_back(tech);
    }



    MapData md;
    md.width = terrainMap_.getWidth();
    md.height = terrainMap_.getHeight();
    md.terrainTypes.resize(md.height, std::vector<int>(md.width, 0));

    for (int y = 0; y < md.height; ++y) {
        for (int x = 0; x < md.width; ++x) {
            std::string tName = terrainMap_.getTerrainAt(x, y, false).getName();
            if (tName == "Forest") md.terrainTypes[y][x] = 1;
            else if (tName == "Swamp") md.terrainTypes[y][x] = 2;
            else md.terrainTypes[y][x] = 0;
        }
    }



    std::vector<NeutralObjectData> objects;
    for (int y = 0; y < md.height; ++y) {
        for (int x = 0; x < md.width; ++x) {
            const NeutralObject* obj = terrainMap_.getNeutralObjectAt(x, y);
            if (obj != nullptr) {
                NeutralObjectData nod;
                nod.type = obj->getName();
                nod.x = obj->getX();
                nod.y = obj->getY();
                if (const auto* chest = dynamic_cast<const TreasureChest*>(obj)) {
                    nod.isUsed = chest->isCollected();
                    nod.paramValue = 150;
                }
                else if (nod.type == "Trap") {
                    nod.paramValue = 45;
                }
                else if (nod.type == "EnergySource") {
                    nod.paramValue = 30;
                }
                objects.push_back(nod);
            }
        }
    }



    return GameMemento(std::move(units), std::move(bd), std::move(md), std::move(objects), progress_, 1, 0);
}

void GameEngine::restore(const GameMemento& memento) {
    const MapData& md = memento.getMapData();
    if (md.width != terrainMap_.getWidth() || md.height != terrainMap_.getHeight()) {
        throw std::runtime_error("Error: saved map dimensions do not match current map");
    }

    std::vector<std::unique_ptr<Unit>> restoredUnits;
    for (const auto& ud : memento.getUnitsData()) {
        auto u = createUnitInstance(ud.type, ud.x, ud.y);
        u->restoreState(ud.id, ud.currentHp, ud.x, ud.y);
        restoredUnits.push_back(std::move(u));
    }

    std::vector<Building> restoredBuildings;
    for (const auto& bData : memento.getBaseData().buildings) {
        Building b(bData.type, bData.x, bData.y);
        for (int lvl = 1; lvl < bData.level; ++lvl) {
            b.upgrade();
        }
        restoredBuildings.push_back(b);
    }

    std::set<std::string> restoredResearches(
        memento.getBaseData().completedResearches.begin(),
        memento.getBaseData().completedResearches.end()
    );

    playerBase_.detachFromField(field_);
    field_.clearAll();

    auto plain = std::make_shared<Plain>();
    auto forest = std::make_shared<Forest>();
    auto swamp = std::make_shared<Swamp>();

    for (int y = 0; y < md.height; ++y) {
        for (int x = 0; x < md.width; ++x) {
            int code = md.terrainTypes[y][x];
            if (code == 1) terrainMap_.setTerrainAt(x, y, forest);
            else if (code == 2) terrainMap_.setTerrainAt(x, y, swamp);
            else terrainMap_.setTerrainAt(x, y, plain);

            terrainMap_.setNeutralObjectAt(x, y, nullptr);
        }
    }

    for (const auto& nod : memento.getNeutralObjectsData()) {
        if (nod.type == "TreasureChest") {
            auto chest = std::make_shared<TreasureChest>(nod.x, nod.y, nod.paramValue > 0 ? nod.paramValue : 100);
            chest->setCollected(nod.isUsed);
            terrainMap_.setNeutralObjectAt(nod.x, nod.y, chest);
        }
        else if (nod.type == "Trap") {
            terrainMap_.setNeutralObjectAt(nod.x, nod.y, std::make_shared<Trap>(nod.x, nod.y, nod.paramValue > 0 ? nod.paramValue : 35));
        }
        else if (nod.type == "Altar") {
            terrainMap_.setNeutralObjectAt(nod.x, nod.y, std::make_shared<Altar>(nod.x, nod.y));
        }
        else if (nod.type == "EnergySource") {
            terrainMap_.setNeutralObjectAt(nod.x, nod.y, std::make_shared<EnergySource>(nod.x, nod.y, nod.paramValue > 0 ? nod.paramValue : 30));
        }
    }

    const BaseData& bd = memento.getBaseData();
    playerBase_.restoreState(bd.x, bd.y, bd.currentHp, bd.resources, bd.ownedUnitIDs, restoredBuildings, restoredResearches);

    for (auto& u : restoredUnits) {
        int uID = u->getId();
        int ux = u->getX();
        int uy = u->getY();
        field_.addUnit(std::move(u), ux, uy);
        if (playerBase_.hasUnit(uID)) {
            if (Unit* placed = field_.getUnit(ux, uy)) {
                placed->subscribe(&playerBase_);
            }
        }
    }

    progress_ = memento.getGameProgressData();
}