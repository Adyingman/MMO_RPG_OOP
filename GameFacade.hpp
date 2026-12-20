#pragma once 

#include "GameMediator.hpp"
#include <string>
#include <memory>

class Handler;

class GameFacade {
private:
    GameMediator mediator_;
    std::unique_ptr<Handler> chainHead_;

public:
    GameFacade(GameField& field, TerrainMap& terrainMap, Base& base);
    ~GameFacade();

    void setHandlerChain(std::unique_ptr<Handler> head);

    std::string processInput(std::string& input);

    std::string createUnit(const std::string& unitType, int x, int y);
    std::string moveUnit(int unitId, int toX, int toY);
    std::string attack(int attackerId, int targetId);
    std::string collectResource(int unitId, int x, int y);
    std::string heal(int healerId, int targetId);
    std::string buildBuilding(const std::string& buildingType, int x, int y);
    std::string research(const std::string& techName);
    std::string distributeResources(const std::string& resourceType, int buildingId, int amount);
    std::string produceUnit(const std::string& unitType, int buildingId);
    std::string getStats(const std::string& category = "all") const;
};