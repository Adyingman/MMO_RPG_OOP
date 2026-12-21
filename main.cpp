#include "GameField.hpp"
#include "Terrain.hpp"
#include "NeutralObject.hpp"
#include "Base.hpp"
#include "GameFacade.hpp"
#include "Handler.hpp"
#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <memory>

std::unique_ptr<Handler> buildCommandChain() {
    auto head = std::make_unique<SetLoggerHandler>();
    Handler* tail = head.get();

    tail = tail->setNext(std::make_unique<SetFormatHandler>());
    tail = tail->setNext(std::make_unique<SaveHandler>());
    tail = tail->setNext(std::make_unique<LoadHandler>());
    tail = tail->setNext(std::make_unique<CreateHandler>());
    tail = tail->setNext(std::make_unique<MoveHandler>());
    tail = tail->setNext(std::make_unique<AttackHandler>());
    tail = tail->setNext(std::make_unique<DamageHandler>());
    tail = tail->setNext(std::make_unique<CollectHandler>());
    tail = tail->setNext(std::make_unique<HealHandler>());
    tail = tail->setNext(std::make_unique<BuildHandler>());
    tail = tail->setNext(std::make_unique<ResearchHandler>());
    tail = tail->setNext(std::make_unique<DistributeHandler>());
    tail = tail->setNext(std::make_unique<ProduceHandler>());
    tail = tail->setNext(std::make_unique<StatsHandler>());
    tail = tail->setNext(std::make_unique<HelpHandler>());

    return head;
}

void runCommand(GameFacade& facade, const std::string& rawCmd) {
    std::string cmd = rawCmd;
    std::cout << "> " << cmd << "\n";
    try {
        std::string res = facade.processInput(cmd);
        std::cout << res << "\n\n";
    }
    catch (const std::exception& e) {
        std::cout << "[Rejected] " << e.what() << "\n\n";
    }
}

int main() {
    std::remove("game1.sav");
    std::remove("mid.sav");

    GameField field(12, 12, 10);
    TerrainMap terrainMap(12, 12);
    Base playerBase(0, 0, 500, 20, 500, 8);

    terrainMap.setTerrainAt(4, 4, std::make_shared<Forest>());
    terrainMap.setTerrainAt(6, 6, std::make_shared<Swamp>());
    terrainMap.setNeutralObjectAt(1, 1, std::make_shared<TreasureChest>(1, 1, 150));

    GameFacade facade(field, terrainMap, playerBase);
    facade.setHandlerChain(buildCommandChain());

    std::cout << "====================================================================\n";
    std::cout << "  MMO RPG (Lab 5): State Serialization, Memento, RAII & CRC32\n";
    std::cout << "====================================================================\n\n";



    std::cout << "=== SCENARIO 1: Save Initial Game State ===\n";
    runCommand(facade, "create unit infantry at 5,5");
    runCommand(facade, "move unit 1 to 10,10");
    runCommand(facade, "build barracks at 3,3");
    runCommand(facade, "research attack_upgrade");
    runCommand(facade, "save game1.sav");



    std::cout << "=== SCENARIO 2: Modify State & Restore from game1.sav ===\n";
    runCommand(facade, "move unit 1 to 1,1");
    runCommand(facade, "collect unit 1 from 1,1");
    runCommand(facade, "damage unit 1 50");
    runCommand(facade, "stats units");

    // Загружаем game1.sav — юнит ID 1 должен вернуться на (10,10) с полным здоровьем 120/120
    runCommand(facade, "load game1.sav");
    runCommand(facade, "stats");



    std::cout << "=== SCENARIO 3: Corrupted Save File Validation (CRC32) ===\n";
    {
        std::fstream corruptStream("game1.sav", std::ios::in | std::ios::out | std::ios::binary);
        if (corruptStream.is_open()) {
            corruptStream.seekp(-5, std::ios::end);
            corruptStream.put('X');
        }
    }
    // Попытка загрузки должна быть отклонена, а текущее состояние (юнит на 10,10) — сохранено
    runCommand(facade, "load game1.sav");
    runCommand(facade, "stats units");



    std::cout << "=== SCENARIO 4: Mid-Combat Quick Save & Reload (mid.sav) ===\n";
    runCommand(facade, "create unit archer at 9,10");
    runCommand(facade, "save mid.sav");

    // Уничтожаем юнита ID 1 в бою
    runCommand(facade, "damage unit 1 300");
    runCommand(facade, "stats units");

    // Восстанавливаем снимок mid.sav без перезапуска программы — юнит ID 1 снова жив
    runCommand(facade, "load mid.sav");
    runCommand(facade, "stats units");

    // Интерактивный режим
    std::cout << "=== Interactive Mode (type 'save <file>', 'load <file>', 'help' or 'exit') ===\n";
    std::string userInput;
    while (true) {
        std::cout << "cmd> ";
        if (!std::getline(std::cin, userInput) || userInput == "exit" || userInput == "quit") {
            break;
        }
        if (!userInput.empty()) {
            runCommand(facade, userInput);
        }
    }

    playerBase.detachFromField(field);
    return 0;
}