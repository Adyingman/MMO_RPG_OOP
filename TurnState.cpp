#include "TurnState.hpp"
#include <sstream>

TurnStartState::TurnStartState(IGameContext* context) : ITurnState(context) {}

std::string TurnStartState::getStateName() const {
    return "TurnStartState";
}

void TurnStartState::enter() {
    auto& st = game_->getState();
    st.remainingActions = game_->getRules().getMaxActionsPerTurn();
    if (st.logger) {
        st.logger->log(LogEvent("INFO", "STATE", "Turn " + std::to_string(st.turnNumber) +
            " started for Player " + std::to_string(st.currentPlayer) +
            " (actions: " + std::to_string(st.remainingActions) + ")"));
    }
    game_->changeState(std::make_unique<WaitingForActionState>(game_));
}

void TurnStartState::exit() {}

std::string TurnStartState::handleInput(const std::string& /*cmd*/) {
    return "Initializing turn...";
}



WaitingForActionState::WaitingForActionState(IGameContext* context) : ITurnState(context) {}

std::string WaitingForActionState::getStateName() const {
    return "WaitingForActionState";
}

void WaitingForActionState::enter() {}

void WaitingForActionState::exit() {}

std::string WaitingForActionState::handleInput(const std::string& cmd) {
    auto& st = game_->getState();

    if (cmd == "next_turn") {
        game_->changeState(std::make_unique<TurnEndState>(game_));
        return "Turn ended manually by Player " + std::to_string(st.currentPlayer);
    }

    if (cmd == "end_game") {
        st.isFinished = true;
        st.outcomeMessage = "Game terminated manually.";
        game_->changeState(std::make_unique<GameOverState>(game_));
        return st.outcomeMessage;
    }

    std::string mutableCmd = cmd;
    std::string result = st.facade.processInput(mutableCmd);

    if (cmd.rfind("stats", 0) != 0 && cmd != "help") {
        st.remainingActions--;
        if (st.remainingActions <= 0) {
            game_->changeState(std::make_unique<TurnEndState>(game_));
        }
    }

    return result;
}



TurnEndState::TurnEndState(IGameContext* context) : ITurnState(context) {}

std::string TurnEndState::getStateName() const {
    return "TurnEndState";
}

void TurnEndState::enter() {
    auto& st = game_->getState();
    auto& rules = game_->getRules();

    rules.onTurnEnd(st);

    if (rules.isVictory(st)) {
        st.isFinished = true;
        st.outcomeMessage = "VICTORY! Mode: " + rules.getModeName() +
            " | Winner: Player " + std::to_string(st.currentPlayer) +
            " | Scores: P1=" + std::to_string(st.scores[0]) +
            (st.playerCount == 2 ? ", P2=" + std::to_string(st.scores[1]) : "");
        game_->changeState(std::make_unique<GameOverState>(game_));
        return;
    }

    if (rules.isDefeat(st)) {
        st.isFinished = true;
        st.outcomeMessage = "DEFEAT! Mode: " + rules.getModeName() +
            " | Base destroyed or forces eliminated on turn " + std::to_string(st.turnNumber);
        game_->changeState(std::make_unique<GameOverState>(game_));
        return;
    }

    game_->nextTurn();
}

void TurnEndState::exit() {}

std::string TurnEndState::handleInput(const std::string& /*cmd*/) {
    return "Processing end of turn...";
}



GameOverState::GameOverState(IGameContext* context) : ITurnState(context) {}

std::string GameOverState::getStateName() const {
    return "GameOverState";
}

void GameOverState::enter() {
    auto& st = game_->getState();
    if (st.logger) {
        st.logger->log(LogEvent("ALERT", "STATE", "GAME OVER: " + st.outcomeMessage));
    }
}

void GameOverState::exit() {}

std::string GameOverState::handleInput(const std::string& cmd) {
    if (cmd.rfind("stats", 0) == 0) {
        std::string mutableCmd = cmd;
        return game_->getState().facade.processInput(mutableCmd);
    }
    return "Game is already over (" + game_->getState().outcomeMessage + "). Input ignored.";
}