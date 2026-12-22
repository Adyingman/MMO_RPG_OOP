#pragma once 

#include <string>
#include <memory>

class GameFacade;

class ICommand {
public:
    virtual ~ICommand() = default;
    virtual std::string execute(GameFacade& facade) = 0;
};



class CreateUnitCommand : public ICommand {
private:
    std::string unitType;
    int x;
    int y;
public:
    CreateUnitCommand(const std::string& type, int posX, int posY);
    std::string execute(GameFacade& facade) override;
};

class MoveUnitCommand : public ICommand {
private:
    int unitId;
    int toX;
    int toY;
public:
    MoveUnitCommand(int id, int x, int y);
    std::string execute(GameFacade& facade) override;
};

class AttackCommand : public ICommand {
private:
    int attackerId;
    int targetId;
public:
    AttackCommand(int attacker, int target);
    std::string execute(GameFacade& facade) override;
};

class CollectResourceCommand : public ICommand {
private:
    int unitId;
    int x;
    int y;
public:
    CollectResourceCommand(int id, int posX, int posY);
    std::string execute(GameFacade& facade) override;
};

class HealCommand : public ICommand {
private:
    int healerId;
    int targetId;
public:
    HealCommand(int healer, int target);
    std::string execute(GameFacade& facade) override;
};



class BuildBuildingCommand : public ICommand {
private:
    std::string buildingType;
    int x;
    int y;
public:
    BuildBuildingCommand(const std::string& type, int posX, int posY);
    std::string execute(GameFacade& facade) override;
};

class ResearchCommand : public ICommand {
private:
    std::string techName;
public:
    explicit ResearchCommand(const std::string& tech);
    std::string execute(GameFacade& facade) override;
};

class DistributeResourcesCommand : public ICommand {
private:
    std::string resourceType;
    int buildingId;
    int amount;
public:
    DistributeResourcesCommand(const std::string& resType, int bId, int amt);
    std::string execute(GameFacade& facade) override;
};

class ProduceUnitCommand : public ICommand {
private:
    std::string unitType;
    int buildingId;
public:
    ProduceUnitCommand(const std::string& type, int bId);
    std::string execute(GameFacade& facade) override;
};



class StatsCommand : public ICommand {
private:
    std::string category;
public:
    explicit StatsCommand(const std::string& cat = "all");
    std::string execute(GameFacade& facade) override;
};

class SetLoggerCommand : public ICommand {
private:
    std::string loggerType;
    std::string filename;
public:
    SetLoggerCommand(const std::string& type, const std::string& file = "game_log.json");
    std::string execute(GameFacade& facade) override;
};

class SetFormatCommand : public ICommand {
private:
    std::string formatType;
public:
    explicit SetFormatCommand(const std::string& fmt);
    std::string execute(GameFacade& facade) override;
};

class DamageUnitCommand : public ICommand {
private:
    int unitID;
    int damage;
public:
    DamageUnitCommand(int id, int dmg);
    std::string execute(GameFacade& facade) override;
};



class SaveCommand : public ICommand {
private:
    std::string filename;
public:
    explicit SaveCommand(const std::string& file);
    std::string execute(GameFacade& facade) override;
};

class LoadCommand : public ICommand {
private:
    std::string filename;
public:
    explicit LoadCommand(const std::string& file);
    std::string execute(GameFacade& facade) override;
};



class SessionControlCommand : public ICommand {
private:
    std::string action;
public:
    explicit SessionControlCommand(const std::string& act);
    std::string execute(GameFacade& facade) override;
};



class HelpCommand : public ICommand {
public:
    std::string execute(GameFacade& facade) override;
};