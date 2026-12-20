#include "GameFacade.hpp"
#include "Handler.hpp"
#include "Command.hpp"
#include <stdexcept>

GameFacade::GameFacade(GameField& field, TerrainMap& terrainMap, Base& base)
    : mediator_(field, terrainMap, base), chainHead_(nullptr) {
}

GameFacade::~GameFacade() = default;

void GameFacade::setHandlerChain(std::unique_ptr<Handler> head) {
    chainHead_ = std::move(head);
}

std::string GameFacade::processInput(std::string& input) {
    if (chainHead_ == nullptr) {
        throw std::runtime_error("Error: command handler chain is not initialized");
    }

    std::unique_ptr<ICommand> cmd = chainHead_->handle(input);
    if (cmd == nullptr) {
        throw std::invalid_argument("Error: unknown command '" + input + "'. Type 'help' for available commands.");
    }

    return cmd->execute(*this);
}

std::string GameFacade::createUnit(const std::string& unitType, int x, int y) {
    return mediator_.createUnit(unitType, x, y);
}

std::string GameFacade::moveUnit(int unitId, int toX, int toY) {
    return mediator_.moveUnit(unitId, toX, toY);
}

std::string GameFacade::attack(int attackerId, int targetId) {
    return mediator_.attack(attackerId, targetId);
}

std::string GameFacade::collectResource(int unitId, int x, int y) {
    return mediator_.collectResource(unitId, x, y);
}

std::string GameFacade::heal(int healerId, int targetId) {
    return mediator_.heal(healerId, targetId);
}

std::string GameFacade::buildBuilding(const std::string& buildingType, int x, int y) {
    return mediator_.buildBuilding(buildingType, x, y);
}

std::string GameFacade::research(const std::string& techName) {
    return mediator_.research(techName);
}

std::string GameFacade::distributeResources(const std::string& resourceType, int buildingId, int amount) {
    return mediator_.distributeResources(resourceType, buildingId, amount);
}

std::string GameFacade::produceUnit(const std::string& unitType, int buildingId) {
    return mediator_.produceUnit(unitType, buildingId);
}

std::string GameFacade::getStats(const std::string& category) const {
    return mediator_.getStats(category);
}