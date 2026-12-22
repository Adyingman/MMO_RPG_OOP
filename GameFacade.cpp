#include "GameFacade.hpp"
#include "Handler.hpp"
#include "Command.hpp"
#include <stdexcept>

GameFacade::GameFacade(GameField& field, TerrainMap& terrainMap, Base& base)
    : logger_(std::make_shared<LoggingProxy>()),
    mediator_(field, terrainMap, base, logger_),
    engine_(field, terrainMap, base),
    chainHead_(nullptr) {
}

GameFacade::~GameFacade() = default;

void GameFacade::setHandlerChain(std::unique_ptr<Handler> head) {
    chainHead_ = std::move(head);
}

std::string GameFacade::processInput(std::string& input) {
    if (chainHead_ == nullptr) {
        throw std::runtime_error("Error: command handler chain is not initialized");
    }

    if (logger_) {
        logger_->log(LogEvent("INFO", "USER", input));
    }

    std::unique_ptr<ICommand> cmd = chainHead_->handle(input);
    if (cmd == nullptr) {
        if (logger_) {
            logger_->log(LogEvent("ERROR", "USER", "Unknown command: " + input));
        }
        throw std::invalid_argument("Error: unknown command '" + input + "'. Type 'help' for available commands.");
    }

    return cmd->execute(*this);
}

std::string GameFacade::setLogger(const std::string& type, const std::string& filename) {
    logger_->setLoggerFromString(type, filename);
    return "Logger switched to '" + type + "'" + (type == "file" ? " (" + filename + ")" : "");
}

std::string GameFacade::setFormat(const std::string& formatType) {
    logger_->setFormatterFromString(formatType);
    return "Log format switched to '" + formatType + "'";
}

std::string GameFacade::saveGame(const std::string& filename) {
    GameSaver::save(engine_, filename);
    std::string msg = "Game state saved to '" + filename + "'";
    if (logger_) {
        logger_->log(LogEvent("INFO", "SAVE", msg));
    }
    return msg;
}

std::string GameFacade::loadGame(const std::string& filename) {
    GameMemento memento = GameLoader::load(filename);
    engine_.restore(memento);
    std::string msg = "Game state restored from '" + filename + "'";
    if (logger_) {
        logger_->log(LogEvent("INFO", "LOAD", msg));
    }
    return msg;
}

std::string GameFacade::createUnit(const std::string& unitType, int x, int y) {
    return mediator_.createUnit(unitType, x, y);
}

std::string GameFacade::moveUnit(int unitID, int toX, int toY) {
    return mediator_.moveUnit(unitID, toX, toY);
}

std::string GameFacade::attack(int attackerID, int targetID) {
    return mediator_.attack(attackerID, targetID);
}

std::string GameFacade::damageUnit(int unitID, int rawDamage) {
    return mediator_.damageUnit(unitID, rawDamage);
}

std::string GameFacade::collectResource(int unitID, int x, int y) {
    return mediator_.collectResource(unitID, x, y);
}

std::string GameFacade::heal(int healerID, int targetID) {
    return mediator_.heal(healerID, targetID);
}

std::string GameFacade::buildBuilding(const std::string& buildingType, int x, int y) {
    return mediator_.buildBuilding(buildingType, x, y);
}

std::string GameFacade::research(const std::string& techName) {
    return mediator_.research(techName);
}

std::string GameFacade::distributeResources(const std::string& resourceType, int buildingID, int amount) {
    return mediator_.distributeResources(resourceType, buildingID, amount);
}

std::string GameFacade::produceUnit(const std::string& unitType, int buildingID) {
    return mediator_.produceUnit(unitType, buildingID);
}

std::string GameFacade::getStats(const std::string& category) const {
    return mediator_.getStats(category);
}


std::shared_ptr<LoggingProxy> GameFacade::getLogger() const {
    return logger_;
}