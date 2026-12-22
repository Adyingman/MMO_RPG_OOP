#pragma once

#include "GameSessionState.hpp"
#include "IGameRules.hpp"
#include <string>
#include <memory>

class ITurnState;

class IGameContext {
public:
    virtual ~IGameContext() = default;
    virtual GameSessionState& getState() = 0;
    virtual const GameSessionState& getState() const = 0;
    virtual IGameRules& getRules() = 0;
    virtual void changeState(std::unique_ptr<ITurnState> newState) = 0;
    virtual void nextTurn() = 0;
};

class ITurnState {
protected:
    IGameContext* game_;
public:
    explicit ITurnState(IGameContext* context) : game_(context) {}
    virtual ~ITurnState() = default;

    virtual std::string getStateName() const = 0;
    virtual void enter() = 0;
    virtual void exit() = 0;
    virtual std::string handleInput(const std::string& cmd) = 0;
};

class TurnStartState : public ITurnState {
public:
    explicit TurnStartState(IGameContext* context);
    std::string getStateName() const override;
    void enter() override;
    void exit() override;
    std::string handleInput(const std::string& cmd) override;
};

class WaitingForActionState : public ITurnState {
public:
    explicit WaitingForActionState(IGameContext* context);
    std::string getStateName() const override;
    void enter() override;
    void exit() override;
    std::string handleInput(const std::string& cmd) override;
};

class TurnEndState : public ITurnState {
public:
    explicit TurnEndState(IGameContext* context);
    std::string getStateName() const override;
    void enter() override;
    void exit() override;
    std::string handleInput(const std::string& cmd) override;
};

class GameOverState : public ITurnState {
public:
    explicit GameOverState(IGameContext* context);
    std::string getStateName() const override;
    void enter() override;
    void exit() override;
    std::string handleInput(const std::string& cmd) override;
};