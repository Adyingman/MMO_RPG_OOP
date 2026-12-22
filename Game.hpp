#pragma once

#include "TurnState.hpp"
#include "GameSessionState.hpp"
#include "IGameRules.hpp"
#include <memory>
#include <string>
#include <stdexcept>
#include <type_traits>

template <typename Rules, int Players = 1>
class Game : public IGameContext {
    static_assert(std::is_base_of_v<IGameRules, Rules>, "Rules must derive from IGameRules");
    static_assert(Players >= 1, "Players count must be at least 1");

private:
    Rules gameRules_;
    std::unique_ptr<GameSessionState> gameState_;
    std::unique_ptr<ITurnState> currentState_;

    Game(Rules rules, GameField& field, TerrainMap& terrainMap, Base& base,
        GameFacade& facade, std::shared_ptr<LoggingProxy> logger)
        : gameRules_(std::move(rules)),
        gameState_(std::make_unique<GameSessionState>(field, terrainMap, base, facade, std::move(logger), Players)),
        currentState_(nullptr) {
    }

public:
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    Game(Game&&) = delete;
    Game& operator=(Game&&) = delete;

    static Game& getInstance(Rules rules, GameField& field, TerrainMap& terrainMap, Base& base,
        GameFacade& facade, std::shared_ptr<LoggingProxy> logger = nullptr) {
        static Game instance(std::move(rules), field, terrainMap, base, facade, logger);
        instance.reconfigure(std::move(rules), field, terrainMap, base, facade, std::move(logger));
        return instance;
    }

    void reconfigure(Rules rules, GameField& field, TerrainMap& terrainMap, Base& base,
        GameFacade& facade, std::shared_ptr<LoggingProxy> logger = nullptr) {
        gameRules_ = std::move(rules);
        gameState_ = std::make_unique<GameSessionState>(field, terrainMap, base, facade, std::move(logger), Players);
        currentState_.reset();
    }

    void start() {
        gameRules_.setup(*gameState_);
        changeState(std::make_unique<TurnStartState>(this));
    }

    void changeState(std::unique_ptr<ITurnState> newState) override {
        if (!newState) {
            throw std::invalid_argument("Error: new turn state cannot be null");
        }
        std::string oldName = currentState_ ? currentState_->getStateName() : "None";
        std::string newName = newState->getStateName();

        if (currentState_) {
            currentState_->exit();
        }
        if (gameState_->logger) {
            gameState_->logger->log(LogEvent("INFO", "STATE", "Transition: " + oldName + " -> " + newName));
        }
        currentState_ = std::move(newState);
        currentState_->enter();
    }

    void nextTurn() override {
        gameState_->turnNumber++;
        gameState_->currentPlayer = 1;
        changeState(std::make_unique<TurnStartState>(this));
    }

    std::string executeCommand(const std::string& cmd) {
        if (!currentState_) {
            throw std::runtime_error("Error: game session has not been started. Call start() first.");
        }
        return currentState_->handleInput(cmd);
    }

    int getCurrentPlayer() const {
        return gameState_->currentPlayer;
    }

    std::string getCurrentStateName() const {
        return currentState_ ? currentState_->getStateName() : "Uninitialized";
    }

    GameSessionState& getState() override { return *gameState_; }
    const GameSessionState& getState() const override { return *gameState_; }
    IGameRules& getRules() override { return gameRules_; }
};



template <typename Rules>
class Game<Rules, 2> : public IGameContext {
    static_assert(std::is_base_of_v<IGameRules, Rules>, "Rules must derive from IGameRules");

private:
    Rules gameRules_;
    std::unique_ptr<GameSessionState> gameState_;
    std::unique_ptr<ITurnState> currentState_;

    Game(Rules rules, GameField& field, TerrainMap& terrainMap, Base& base,
        GameFacade& facade, std::shared_ptr<LoggingProxy> logger)
        : gameRules_(std::move(rules)),
        gameState_(std::make_unique<GameSessionState>(field, terrainMap, base, facade, std::move(logger), 2)),
        currentState_(nullptr) {
    }

public:
    Game(const Game&) = delete;
    Game& operator=(const Game&) = delete;
    Game(Game&&) = delete;
    Game& operator=(Game&&) = delete;

    static Game& getInstance(Rules rules, GameField& field, TerrainMap& terrainMap, Base& base,
        GameFacade& facade, std::shared_ptr<LoggingProxy> logger = nullptr) {
        static Game instance(std::move(rules), field, terrainMap, base, facade, logger);
        instance.reconfigure(std::move(rules), field, terrainMap, base, facade, std::move(logger));
        return instance;
    }

    void reconfigure(Rules rules, GameField& field, TerrainMap& terrainMap, Base& base,
        GameFacade& facade, std::shared_ptr<LoggingProxy> logger = nullptr) {
        gameRules_ = std::move(rules);
        gameState_ = std::make_unique<GameSessionState>(field, terrainMap, base, facade, std::move(logger), 2);
        currentState_.reset();
    }

    void start() {
        gameRules_.setup(*gameState_);
        changeState(std::make_unique<TurnStartState>(this));
    }

    void changeState(std::unique_ptr<ITurnState> newState) override {
        if (!newState) {
            throw std::invalid_argument("Error: new turn state cannot be null");
        }
        std::string oldName = currentState_ ? currentState_->getStateName() : "None";
        std::string newName = newState->getStateName();

        if (currentState_) {
            currentState_->exit();
        }
        if (gameState_->logger) {
            gameState_->logger->log(LogEvent("INFO", "STATE", "[2P Mode] Transition: " + oldName + " -> " + newName));
        }
        currentState_ = std::move(newState);
        currentState_->enter();
    }

    void nextTurn() override {
        if (gameState_->currentPlayer == 1) {
            gameState_->currentPlayer = 2;
        }
        else {
            gameState_->currentPlayer = 1;
            gameState_->turnNumber++;
        }
        changeState(std::make_unique<TurnStartState>(this));
    }

    std::string executeCommand(const std::string& cmd) {
        if (!currentState_) {
            throw std::runtime_error("Error: 2-player game session has not been started.");
        }
        return currentState_->handleInput(cmd);
    }

    int getCurrentPlayer() const {
        return gameState_->currentPlayer;
    }

    int getPlayerScore(int playerIdx) const {
        return (playerIdx == 1 || playerIdx == 2) ? gameState_->scores[playerIdx - 1] : 0;
    }

    std::string getCurrentStateName() const {
        return currentState_ ? currentState_->getStateName() : "Uninitialized";
    }

    GameSessionState& getState() override { return *gameState_; }
    const GameSessionState& getState() const override { return *gameState_; }
    IGameRules& getRules() override { return gameRules_; }
};