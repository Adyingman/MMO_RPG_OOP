#pragma once 

#include "Command.hpp"
#include <string>
#include <memory>

class Handler {
protected:
    std::unique_ptr<Handler> next_;

    static bool parseCoords(const std::string& token, int& x, int& y);
    static bool parseInt(const std::string& token, int& value);

public:
    Handler() : next_(nullptr) {}
    virtual ~Handler() = default;

    Handler* setNext(std::unique_ptr<Handler> nextHandler);

    virtual std::unique_ptr<ICommand> handle(std::string& cmd);
};



class CreateHandler : public Handler {
public:
    std::unique_ptr<ICommand> handle(std::string& cmd) override;
};

class MoveHandler : public Handler {
public:
    std::unique_ptr<ICommand> handle(std::string& cmd) override;
};

class AttackHandler : public Handler {
public:
    std::unique_ptr<ICommand> handle(std::string& cmd) override;
};

class CollectHandler : public Handler {
public:
    std::unique_ptr<ICommand> handle(std::string& cmd) override;
};

class HealHandler : public Handler {
public:
    std::unique_ptr<ICommand> handle(std::string& cmd) override;
};

class BuildHandler : public Handler {
public:
    std::unique_ptr<ICommand> handle(std::string& cmd) override;
};

class ResearchHandler : public Handler {
public:
    std::unique_ptr<ICommand> handle(std::string& cmd) override;
};

class DistributeHandler : public Handler {
public:
    std::unique_ptr<ICommand> handle(std::string& cmd) override;
};

class ProduceHandler : public Handler {
public:
    std::unique_ptr<ICommand> handle(std::string& cmd) override;
};

class StatsHandler : public Handler {
public:
    std::unique_ptr<ICommand> handle(std::string& cmd) override;
};

class SetLoggerHandler : public Handler {
public:
    std::unique_ptr<ICommand> handle(std::string& cmd) override;
};

class SetFormatHandler : public Handler {
public:
    std::unique_ptr<ICommand> handle(std::string& cmd) override;
};

class DamageHandler : public Handler {
public:
    std::unique_ptr<ICommand> handle(std::string& cmd) override;
};

class SaveHandler : public Handler {
public:
    std::unique_ptr<ICommand> handle(std::string& cmd) override;
};

class LoadHandler : public Handler {
public:
    std::unique_ptr<ICommand> handle(std::string& cmd) override;
};

class SessionControlHandler : public Handler {
public:
    std::unique_ptr<ICommand> handle(std::string& cmd) override;
};

class HelpHandler : public Handler {
public:
    std::unique_ptr<ICommand> handle(std::string& cmd) override;
};