#pragma once

#include "GameField.hpp"
#include "Terrain.hpp"
#include "Base.hpp"
#include "GameFacade.hpp"
#include "LoggingProxy.hpp"
#include <vector>
#include <string>
#include <utility>
#include <memory>

struct GameSessionState {
    GameField& field;
    TerrainMap& terrainMap;
    Base& playerBase;
    GameFacade& facade;
    std::shared_ptr<LoggingProxy> logger;

    int playerCount = 1;
    int currentPlayer = 1;
    int turnNumber = 1;
    int remainingActions = 0;

    std::vector<int> scores{ 0, 0 };

    std::vector<std::pair<int, int>> controlPoints;
    std::vector<int> pointOwners;

    int currentWave = 0;
    int totalWaves = 15;
    int spawnedEnemiesCount = 0;
    bool bossSpawned = false;

    bool isFinished = false;
    std::string outcomeMessage;

    GameSessionState(GameField& gf, TerrainMap& tm, Base& base, GameFacade& gfFacade,
        std::shared_ptr<LoggingProxy> logProxy = nullptr, int players = 1)
        : field(gf),
        terrainMap(tm),
        playerBase(base),
        facade(gfFacade),
        logger(std::move(logProxy)),
        playerCount(players) {
    }
};