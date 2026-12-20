#include "GameField.hpp"
#include "Terrain.hpp"
#include "NeutralObject.hpp"
#include "Base.hpp"
#include "GameFacade.hpp"
#include "Handler.hpp"
#include <iostream>
#include <string>
#include <vector>
#include <memory>

// Сборка цепочки обработчиков пользовательского ввода (Chain of Responsibility)
std::unique_ptr<Handler> buildCommandChain() {
    auto createHandler = std::make_unique<CreateHandler>();
    Handler* tail = createHandler.get();

    tail = tail->setNext(std::make_unique<MoveHandler>());
    tail = tail->setNext(std::make_unique<AttackHandler>());
    tail = tail->setNext(std::make_unique<CollectHandler>());
    tail = tail->setNext(std::make_unique<HealHandler>());
    tail = tail->setNext(std::make_unique<BuildHandler>());
    tail = tail->setNext(std::make_unique<ResearchHandler>());
    tail = tail->setNext(std::make_unique<DistributeHandler>());
    tail = tail->setNext(std::make_unique<ProduceHandler>());
    tail = tail->setNext(std::make_unique<StatsHandler>());
    tail = tail->setNext(std::make_unique<HelpHandler>());

    return createHandler;
}

void runCommand(GameFacade& facade, const std::string& rawCmd) {
    std::string cmd = rawCmd;
    std::cout << "> " << cmd << "\n";
    try {
        std::string result = facade.processInput(cmd);
        std::cout << result << "\n\n";
    }
    catch (const std::exception& e) {
        std::cout << "[Command Rejected] " << e.what() << "\n\n";
    }
}

int main() {
    GameField field(10, 10, 10);
    TerrainMap terrainMap(10, 10);
    Base playerBase(0, 0, 500, 20, 500, 8); // Начальные ресурсы: 500, лимит юнитов: 8

    // Настройка ландшафта и нейтральных объектов на карте
    terrainMap.setTerrainAt(4, 4, std::make_shared<Forest>());
    terrainMap.setTerrainAt(6, 5, std::make_shared<Swamp>());
    terrainMap.setNeutralObjectAt(1, 1, std::make_shared<TreasureChest>(1, 1, 150));
    terrainMap.setNeutralObjectAt(7, 7, std::make_shared<EnergySource>(7, 7, 30));

    GameFacade facade(field, terrainMap, playerBase);
    facade.setHandlerChain(buildCommandChain());

    std::cout << "====================================================================\n";
    std::cout << "  MMO RPG (Lab 3): Facade, Mediator, Command & Chain of Responsibility\n";
    std::cout << "====================================================================\n\n";



    std::vector<std::string> demoScript = {
        "create unit infantry at 5,5",
        "create unit archer at 2,2",
        "create unit cavalry at 8,8",
        "stats",

        "move unit 1 to 4,4",           // Пехота (ID 1) заходит в Лес (4,4)
        "move unit 3 to 4,4",           // Конница (ID 3) получает отказ на вход в Лес (4,4)
        "attack unit 2 target 1",       // Лучник (ID 2) атакует Пехоту (ID 1)
        "heal unit 2 target 1",         // Лечение юнита ID 1
        "stats units",

        "build barracks at 3,3",
        "research attack_upgrade",
        "produce infantry in 1",        // Производит нового юнита рядом с казармой (ID 1)
        "stats buildings",

        "move unit 1 to 1,1",           // Пехота подходит к сундуку на (1,1)
        "collect unit 1 from 1",        // Сбор ресурсов из сундука на (1,1)
        "distribute wood to barracks 50",
        "stats resources",

        // Проверка устойчивости цепочки к некорректному вводу
        "unknown_command test",
        "move unit abc to 1,1"
    };

    for (const auto& cmd : demoScript) {
        runCommand(facade, cmd);
    }

    GameField backupField = field;
    std::cout << "[Regression Check] Deep copy snapshot created. Units in snapshot: "
        << backupField.size() << "\n\n";



    std::cout << "=== Escaping & File->Console->File RAII Check ===\n";
    LogEvent specialEvent("INFO", "USER;\"Admin\"\\Root", "Line1\nLine2;\"quoted\"\\end");
    auto jsonFmt = createFormatter("json");
    auto csvFmt = createFormatter("csv");
    auto textFmt = createFormatter("text");
    std::cout << "  TEXT: " << textFmt->format(specialEvent) << "\n";
    std::cout << "  JSON: " << jsonFmt->format(specialEvent) << "\n";
    std::cout << "  CSV : " << csvFmt->format(specialEvent) << "\n";

    std::remove("second_log.txt");
    runCommand(facade, "set_logger file second_log.txt");
    runCommand(facade, "set_format csv");
    runCommand(facade, "stats resources");
    runCommand(facade, "set_logger console"); // second_log.txt закрыт деструктором FileLogger
    runCommand(facade, "set_logger file game_log.json"); // открыт другой файл
    runCommand(facade, "set_logger console"); // game_log.json закрыт
    std::cout << "\n";



    std::cout << "=== Interactive Mode Started (type 'help' for commands, 'exit' to quit) ===\n";
    std::string userInput;
    while (true) {
        std::cout << "cmd> ";
        if (!std::getline(std::cin, userInput)) {
            break;
        }
        if (userInput.empty()) {
            continue;
        }
        if (userInput == "exit" || userInput == "quit") {
            std::cout << "Exiting game session.\n";
            break;
        }
        runCommand(facade, userInput);
    }

    playerBase.detachFromField(field);
    return 0;
}