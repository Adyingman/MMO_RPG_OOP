#include "Handler.hpp"
#include <sstream>
#include <vector>
#include <stdexcept>

bool Handler::parseCoords(const std::string& token, int& x, int& y) {
    std::size_t commaPos = token.find(',');
    if (commaPos == std::string::npos) {
        return false;
    }
    std::string xStr = token.substr(0, commaPos);
    std::string yStr = token.substr(commaPos + 1);
    return parseInt(xStr, x) && parseInt(yStr, y);
}

bool Handler::parseInt(const std::string& token, int& value) {
    if (token.empty()) {
        return false;
    }
    try {
        std::size_t idx = 0;
        value = std::stoi(token, &idx);
        return idx == token.size();
    }
    catch (...) {
        return false;
    }
}

Handler* Handler::setNext(std::unique_ptr<Handler> nextHandler) {
    Handler* rawPtr = nextHandler.get();
    next_ = std::move(nextHandler);
    return rawPtr;
}

std::unique_ptr<ICommand> Handler::handle(std::string& cmd) {
    if (next_ != nullptr) {
        return next_->handle(cmd);
    }
    return nullptr;
}



static std::vector<std::string> tokenize(const std::string& line) {
    std::istringstream iss(line);
    std::vector<std::string> tokens;
    std::string word;
    while (iss >> word) {
        tokens.push_back(word);
    }
    return tokens;
}



std::unique_ptr<ICommand> CreateHandler::handle(std::string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens[0] == "create") {
        if (tokens.size() != 5 || tokens[1] != "unit" || tokens[3] != "at") {
            throw std::invalid_argument("Syntax error. Expected: create unit <type> at <x>,<y>");
        }
        int x = 0, y = 0;
        if (!parseCoords(tokens[4], x, y)) {
            throw std::invalid_argument("Invalid coordinates format. Expected: <x>,<y>");
        }
        return std::make_unique<CreateUnitCommand>(tokens[2], x, y);
    }
    return Handler::handle(cmd);
}



std::unique_ptr<ICommand> MoveHandler::handle(std::string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens[0] == "move") {
        if (tokens.size() != 5 || tokens[1] != "unit" || tokens[3] != "to") {
            throw std::invalid_argument("Syntax error. Expected: move unit <id> to <x>,<y>");
        }
        int unitId = 0, x = 0, y = 0;
        if (!parseInt(tokens[2], unitId)) {
            throw std::invalid_argument("Invalid unit ID: must be an integer");
        }
        if (!parseCoords(tokens[4], x, y)) {
            throw std::invalid_argument("Invalid coordinates format. Expected: <x>,<y>");
        }
        return std::make_unique<MoveUnitCommand>(unitId, x, y);
    }
    return Handler::handle(cmd);
}



std::unique_ptr<ICommand> AttackHandler::handle(std::string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens[0] == "attack") {
        if (tokens.size() != 5 || tokens[1] != "unit" || tokens[3] != "target") {
            throw std::invalid_argument("Syntax error. Expected: attack unit <attacker_id> target <target_id>");
        }
        int attackerId = 0, targetId = 0;
        if (!parseInt(tokens[2], attackerId) || !parseInt(tokens[4], targetId)) {
            throw std::invalid_argument("Invalid unit IDs in attack command");
        }
        return std::make_unique<AttackCommand>(attackerId, targetId);
    }
    return Handler::handle(cmd);
}



std::unique_ptr<ICommand> CollectHandler::handle(std::string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && (tokens[0] == "collect" || tokens[0] == "gather")) {
        if (tokens.size() < 5 || tokens[1] != "unit" || (tokens[3] != "from" && tokens[3] != "at")) {
            throw std::invalid_argument("Syntax error. Expected: collect|gather unit <ID> from|at <x>,<y>");
        }
        int unitID = 0;
        if (!parseInt(tokens[2], unitID)) {
            throw std::invalid_argument("Invalid unit ID in collect command");
        }

        int x = 0, y = 0;
        if (tokens.size() == 5 && tokens[4] == "forest") {
            return std::make_unique<CollectResourceCommand>(unitID, 4, 4);
        }
        if (tokens.size() == 5 && parseCoords(tokens[4], x, y)) {
            return std::make_unique<CollectResourceCommand>(unitID, x, y);
        }
        if (tokens.size() == 5 && parseInt(tokens[4], x)) {
            return std::make_unique<CollectResourceCommand>(unitID, x, x);
        }
        if (tokens.size() == 6 && parseInt(tokens[4], x) && parseInt(tokens[5], y)) {
            return std::make_unique<CollectResourceCommand>(unitID, x, y);
        }
        throw std::invalid_argument("Invalid target location in collect command");
    }
    return Handler::handle(cmd);
}



std::unique_ptr<ICommand> HealHandler::handle(std::string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens[0] == "heal") {
        if (tokens.size() != 5 || tokens[1] != "unit" || tokens[3] != "target") {
            throw std::invalid_argument("Syntax error. Expected: heal unit <healer_id> target <target_id>");
        }
        int healerId = 0, targetId = 0;
        if (!parseInt(tokens[2], healerId) || !parseInt(tokens[4], targetId)) {
            throw std::invalid_argument("Invalid unit IDs in heal command");
        }
        return std::make_unique<HealCommand>(healerId, targetId);
    }
    return Handler::handle(cmd);
}



std::unique_ptr<ICommand> BuildHandler::handle(std::string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens[0] == "build") {
        if (tokens.size() != 4 || tokens[2] != "at") {
            throw std::invalid_argument("Syntax error. Expected: build <type> at <x>,<y>");
        }
        int x = 0, y = 0;
        if (!parseCoords(tokens[3], x, y)) {
            throw std::invalid_argument("Invalid coordinates format in build command");
        }
        return std::make_unique<BuildBuildingCommand>(tokens[1], x, y);
    }
    return Handler::handle(cmd);
}



std::unique_ptr<ICommand> ResearchHandler::handle(std::string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens[0] == "research") {
        if (tokens.size() != 2) {
            throw std::invalid_argument("Syntax error. Expected: research <tech_name>");
        }
        return std::make_unique<ResearchCommand>(tokens[1]);
    }
    return Handler::handle(cmd);
}



std::unique_ptr<ICommand> DistributeHandler::handle(std::string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens[0] == "distribute") {
        if (tokens.size() != 5 || tokens[2] != "to") {
            throw std::invalid_argument("Syntax error. Expected: distribute <resource> to <building_id> <amount>");
        }
        int buildingId = 0, amount = 0;
        if (!parseInt(tokens[4], amount)) {
            throw std::invalid_argument("Invalid amount in distribute command");
        }
        if (!parseInt(tokens[3], buildingId)) {
            buildingId = 1;
        }
        return std::make_unique<DistributeResourcesCommand>(tokens[1], buildingId, amount);
    }
    return Handler::handle(cmd);
}



std::unique_ptr<ICommand> ProduceHandler::handle(std::string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens[0] == "produce") {
        if (tokens.size() != 4 || tokens[2] != "in") {
            throw std::invalid_argument("Syntax error. Expected: produce <unit_type> in <building_id>");
        }
        int buildingId = 0;
        if (!parseInt(tokens[3], buildingId)) {
            throw std::invalid_argument("Invalid building ID in produce command");
        }
        return std::make_unique<ProduceUnitCommand>(tokens[1], buildingId);
    }
    return Handler::handle(cmd);
}



std::unique_ptr<ICommand> StatsHandler::handle(std::string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens[0] == "stats") {
        if (tokens.size() == 1) {
            return std::make_unique<StatsCommand>("all");
        }
        if (tokens.size() == 2 &&
            (tokens[1] == "units" || tokens[1] == "buildings" || tokens[1] == "resources" || tokens[1] == "all")) {
            return std::make_unique<StatsCommand>(tokens[1]);
        }
        throw std::invalid_argument("Syntax error. Expected: stats [all | units | buildings | resources]");
    }
    return Handler::handle(cmd);
}



std::unique_ptr<ICommand> SetLoggerHandler::handle(std::string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens[0] == "set_logger") {
        if (tokens.size() == 2) {
            return std::make_unique<SetLoggerCommand>(tokens[1]);
        }
        if (tokens.size() == 3 && tokens[1] == "file") {
            return std::make_unique<SetLoggerCommand>(tokens[1], tokens[2]);
        }
        throw std::invalid_argument("Syntax error. Expected: set_logger <console | file <filename> | null>");
    }
    return Handler::handle(cmd);
}



std::unique_ptr<ICommand> SetFormatHandler::handle(std::string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens[0] == "set_format") {
        if (tokens.size() != 2) {
            throw std::invalid_argument("Syntax error. Expected: set_format <text | json | csv>");
        }
        return std::make_unique<SetFormatCommand>(tokens[1]);
    }
    return Handler::handle(cmd);
}



std::unique_ptr<ICommand> DamageHandler::handle(std::string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens[0] == "damage") {
        if (tokens.size() != 4 || tokens[1] != "unit") {
            throw std::invalid_argument("Syntax error. Expected: damage unit <ID> <amount>");
        }
        int unitID = 0, dmg = 0;
        if (!parseInt(tokens[2], unitID) || !parseInt(tokens[3], dmg)) {
            throw std::invalid_argument("Invalid arguments in damage command");
        }
        return std::make_unique<DamageUnitCommand>(unitID, dmg);
    }
    return Handler::handle(cmd);
}



std::unique_ptr<ICommand> SaveHandler::handle(std::string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens[0] == "save") {
        if (tokens.size() != 2) {
            throw std::invalid_argument("Syntax error. Expected: save <filename>");
        }
        return std::make_unique<SaveCommand>(tokens[1]);
    }
    return Handler::handle(cmd);
}

std::unique_ptr<ICommand> LoadHandler::handle(std::string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens[0] == "load") {
        if (tokens.size() != 2) {
            throw std::invalid_argument("Syntax error. Expected: load <filename>");
        }
        return std::make_unique<LoadCommand>(tokens[1]);
    }
    return Handler::handle(cmd);
}



std::unique_ptr<ICommand> SessionControlHandler::handle(std::string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() &&
        (tokens[0] == "start_game" || tokens[0] == "next_turn" || tokens[0] == "end_game")) {
        if (tokens.size() != 1) {
            throw std::invalid_argument("Syntax error. Expected: start_game | next_turn | end_game");
        }
        return std::make_unique<SessionControlCommand>(tokens[0]);
    }
    return Handler::handle(cmd);
}



std::unique_ptr<ICommand> HelpHandler::handle(std::string& cmd) {
    auto tokens = tokenize(cmd);
    if (!tokens.empty() && tokens[0] == "help") {
        return std::make_unique<HelpCommand>();
    }
    return Handler::handle(cmd);
}