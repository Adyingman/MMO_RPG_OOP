#pragma once

#include "GameEngine.hpp"
#include "GameMemento.hpp"
#include <string>

class GameSaver {
public:
    static std::string serializeToJson(const GameMemento& memento);
    static void save(const GameEngine& engine, const std::string& filename);
};

class GameLoader {
public:
    static GameMemento deserializeFromJson(const std::string& jsonStr, int version, uint32_t checksum);
    static GameMemento load(const std::string& filename);
};