#pragma once

#include "GameMediator.hpp"
#include "LoggingProxy.hpp"
#include "GameEngine.hpp"
#include "GamePersistence.hpp"
#include <string>
#include <memory>

class Handler;

class GameFacade {
private:
    std::shared_ptr<LoggingProxy> logger_;
    GameMediator mediator_;
    std::unique_ptr<Handler> chainHead_;

    GameEngine engine_;

public:
    GameFacade(GameField& field, TerrainMap& terrainMap, Base& base);
    ~GameFacade();

    void setHandlerChain(std::unique_ptr<Handler> head);
    std::string processInput(std::string& input);

    std::string setLogger(const std::string& type, const std::string& filename = "game_log.json");
    std::string setFormat(const std::string& formatType);

    std::string createUnit(const std::string& unitType, int x, int y);
    std::string moveUnit(int unitID, int toX, int toY);
    std::string attack(int attackerID, int targetID);
    std::string damageUnit(int unitID, int rawDamage);
    std::string collectResource(int unitID, int x, int y);
    std::string heal(int healerID, int targetID);
    std::string buildBuilding(const std::string& buildingType, int x, int y);
    std::string research(const std::string& techName);
    std::string distributeResources(const std::string& resourceType, int buildingID, int amount);
    std::string produceUnit(const std::string& unitType, int buildingID);
    std::string getStats(const std::string& category = "all") const;

    std::string saveGame(const std::string& filename);
    std::string loadGame(const std::string& filename);

    std::shared_ptr<LoggingProxy> getLogger() const;
};