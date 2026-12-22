#include "Command.hpp"
#include "GameFacade.hpp"

CreateUnitCommand::CreateUnitCommand(const std::string& type, int posX, int posY)
    : unitType(type), x(posX), y(posY) {
}

std::string CreateUnitCommand::execute(GameFacade& facade) {
    return facade.createUnit(unitType, x, y);
}



MoveUnitCommand::MoveUnitCommand(int id, int x, int y)
    : unitId(id), toX(x), toY(y) {
}

std::string MoveUnitCommand::execute(GameFacade& facade) {
    return facade.moveUnit(unitId, toX, toY);
}



AttackCommand::AttackCommand(int attacker, int target)
    : attackerId(attacker), targetId(target) {
}

std::string AttackCommand::execute(GameFacade& facade) {
    return facade.attack(attackerId, targetId);
}



CollectResourceCommand::CollectResourceCommand(int id, int posX, int posY)
    : unitId(id), x(posX), y(posY) {
}

std::string CollectResourceCommand::execute(GameFacade& facade) {
    return facade.collectResource(unitId, x, y);
}



HealCommand::HealCommand(int healer, int target)
    : healerId(healer), targetId(target) {
}

std::string HealCommand::execute(GameFacade& facade) {
    return facade.heal(healerId, targetId);
}



BuildBuildingCommand::BuildBuildingCommand(const std::string& type, int posX, int posY)
    : buildingType(type), x(posX), y(posY) {
}

std::string BuildBuildingCommand::execute(GameFacade& facade) {
    return facade.buildBuilding(buildingType, x, y);
}



ResearchCommand::ResearchCommand(const std::string& tech)
    : techName(tech) {
}

std::string ResearchCommand::execute(GameFacade& facade) {
    return facade.research(techName);
}



DistributeResourcesCommand::DistributeResourcesCommand(const std::string& resType, int bId, int amt)
    : resourceType(resType), buildingId(bId), amount(amt) {
}

std::string DistributeResourcesCommand::execute(GameFacade& facade) {
    return facade.distributeResources(resourceType, buildingId, amount);
}



ProduceUnitCommand::ProduceUnitCommand(const std::string& type, int bId)
    : unitType(type), buildingId(bId) {
}

std::string ProduceUnitCommand::execute(GameFacade& facade) {
    return facade.produceUnit(unitType, buildingId);
}



StatsCommand::StatsCommand(const std::string& cat)
    : category(cat) {
}

std::string StatsCommand::execute(GameFacade& facade) {
    return facade.getStats(category);
}



SetLoggerCommand::SetLoggerCommand(const std::string& type, const std::string& file)
    : loggerType(type), filename(file) {
}

std::string SetLoggerCommand::execute(GameFacade& facade) {
    return facade.setLogger(loggerType, filename);
}

SetFormatCommand::SetFormatCommand(const std::string& fmt)
    : formatType(fmt) {
}

std::string SetFormatCommand::execute(GameFacade& facade) {
    return facade.setFormat(formatType);
}

DamageUnitCommand::DamageUnitCommand(int id, int dmg)
    : unitID(id), damage(dmg) {
}

std::string DamageUnitCommand::execute(GameFacade& facade) {
    return facade.damageUnit(unitID, damage);
}



SaveCommand::SaveCommand(const std::string& file)
    : filename(file) {
}

std::string SaveCommand::execute(GameFacade& facade) {
    return facade.saveGame(filename);
}

LoadCommand::LoadCommand(const std::string& file)
    : filename(file) {
}

std::string LoadCommand::execute(GameFacade& facade) {
    return facade.loadGame(filename);
}



SessionControlCommand::SessionControlCommand(const std::string& act)
    : action(act) {
}

std::string SessionControlCommand::execute(GameFacade& /*facade*/) {
    return "Session control signal: " + action;
}



std::string HelpCommand::execute(GameFacade& /*facade*/) {
    return "Available commands:\n"
        "  create unit <type> at <x>,<y>\n"
        "  move unit <id> to <x>,<y>\n"
        "  attack unit <attacker_id> target <target_id>\n"
        "  collect unit <id> from <x>,<y>  (or: collect unit <id> from <cell_id>)\n"
        "  heal unit <healer_id> target <target_id>\n"
        "  build <type> at <x>,<y>\n"
        "  research <tech_name>\n"
        "  distribute <resource> to <building_type_or_id> <amount>\n"
        "  produce <unit_type> in <building_id>\n"
        "  stats [units | buildings | resources]\n"
        "  help\n"
        "  exit";
}