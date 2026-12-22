#include "GameField.hpp"
#include "Terrain.hpp"
#include "NeutralObject.hpp"
#include "Base.hpp"
#include "GameFacade.hpp"
#include "Handler.hpp"
#include "Game.hpp"
#include "GameRulesImpl.hpp"
#include <iostream>
#include <string>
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
    tail = tail->setNext(std::make_unique<SessionControlHandler>());
    tail = tail->setNext(std::make_unique<HelpHandler>());

    return head;
}

template <typename GameT>
void runTurnCmd(GameT& game, const std::string& cmd) {
    std::cout << "[P" << game.getCurrentPlayer() << " | " << game.getCurrentStateName() << "] > " << cmd << "\n";
    try {
        std::cout << game.executeCommand(cmd) << "\n\n";
    }
    catch (const std::exception& e) {
        std::cout << "[Error] " << e.what() << "\n\n";
    }
}

int main() {
    GameField field(12, 12, 12);
    TerrainMap terrainMap(12, 12);
    Base playerBase(0, 0, 300, 10, 500, 8);
    GameFacade facade(field, terrainMap, playerBase);
    facade.setHandlerChain(buildCommandChain());

    std::cout << "====================================================================\n";
    std::cout << "  MMO RPG (Lab 6): Templates, State Pattern & Singleton\n";
    std::cout << "====================================================================\n\n";



    std::cout << "=== SCENARIO 1: Capture Territory (1 Player) & Singleton Check ===\n";
    auto& game1P = Game<CaptureTerritoryRules, 1>::getInstance(
        CaptureTerritoryRules(3), field, terrainMap, playerBase, facade, facade.getLogger()
    );
    auto& sameGame1P = Game<CaptureTerritoryRules, 1>::getInstance(
        CaptureTerritoryRules(3), field, terrainMap, playerBase, facade, facade.getLogger()
    );
    std::cout << "Singleton address check (&game1P == &sameGame1P): "
        << (&game1P == &sameGame1P ? "TRUE" : "FALSE") << "\n\n";

    game1P.start();

    runTurnCmd(game1P, "move unit 1 to 3,3");
    runTurnCmd(game1P, "move unit 2 to 6,6");

    runTurnCmd(game1P, "move unit 1 to 9,9");
    runTurnCmd(game1P, "next_turn");
    runTurnCmd(game1P, "move unit 1 to 1,1"); // Ввод в GameOverState игнорируется



    std::cout << "=== SCENARIO 2: Capture Territory (2 Players Specialization) ===\n";
    Base base2P(0, 0, 300, 10, 500, 8);
    auto& game2P = Game<CaptureTerritoryRules, 2>::getInstance(
        CaptureTerritoryRules(3), field, terrainMap, base2P, facade, facade.getLogger()
    );
    game2P.start();

    runTurnCmd(game2P, "move unit 3 to 3,3");
    runTurnCmd(game2P, "next_turn"); // Переход хода к Игроку 2

    runTurnCmd(game2P, "move unit 5 to 9,9");
    runTurnCmd(game2P, "next_turn"); // Конец хода Игрока 2 -> возврат хода Игроку 1, раунд 2

    std::cout << "2P Scores -> Player 1: " << game2P.getPlayerScore(1)
        << " | Player 2: " << game2P.getPlayerScore(2) << "\n\n";



    std::cout << "=== SCENARIO 3 & 4: Survival Mode Waves & Defeat -> GameOverState ===\n";
    Base fragileBase(0, 0, 120, 5, 300, 8); // Ограниченное здоровье базы = 120
    auto& survivalGame = Game<SurvivalRules, 1>::getInstance(
        SurvivalRules(15), field, terrainMap, fragileBase, facade, facade.getLogger()
    );
    survivalGame.start();

    while (!survivalGame.getState().isFinished) {
        runTurnCmd(survivalGame, "next_turn");
    }
    runTurnCmd(survivalGame, "create unit infantry at 2,2"); // Проверка игнорирования ввода после поражения

    playerBase.detachFromField(field);
    base2P.detachFromField(field);
    fragileBase.detachFromField(field);
    return 0;
}