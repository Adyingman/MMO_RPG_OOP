#include "GamePersistence.hpp"
#include "FileValidator.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>
#include <cctype>

static std::string escapeStr(const std::string& s) {
    std::ostringstream oss;
    for (char c : s) {
        if (c == '"') oss << "\\\"";
        else if (c == '\\') oss << "\\\\";
        else oss << c;
    }
    return oss.str();
}

static std::string extractStringField(const std::string& obj, const std::string& key) {
    std::string pattern = "\"" + key + "\": \"";
    std::size_t pos = obj.find(pattern);
    if (pos == std::string::npos) {
        throw std::runtime_error("JSON parse error: missing string field '" + key + "'");
    }
    pos += pattern.size();
    std::string result;
    while (pos < obj.size()) {
        if (obj[pos] == '\\' && pos + 1 < obj.size()) {
            result += obj[pos + 1];
            pos += 2;
        }
        else if (obj[pos] == '"') {
            return result;
        }
        else {
            result += obj[pos++];
        }
    }
    throw std::runtime_error("JSON parse error: unterminated string for '" + key + "'");
}

static int extractIntField(const std::string& obj, const std::string& key) {
    std::string pattern = "\"" + key + "\": ";
    std::size_t pos = obj.find(pattern);
    if (pos == std::string::npos) {
        throw std::runtime_error("JSON parse error: missing int field '" + key + "'");
    }
    pos += pattern.size();
    std::size_t endPos = pos;
    if (endPos < obj.size() && obj[endPos] == '-') {
        endPos++;
    }
    while (endPos < obj.size() && std::isdigit(static_cast<unsigned char>(obj[endPos]))) {
        endPos++;
    }
    if (endPos == pos) {
        throw std::runtime_error("JSON parse error: invalid integer for '" + key + "'");
    }
    return std::stoi(obj.substr(pos, endPos - pos));
}

static bool extractBoolField(const std::string& obj, const std::string& key) {
    std::string pattern = "\"" + key + "\": ";
    std::size_t pos = obj.find(pattern);
    if (pos == std::string::npos) {
        throw std::runtime_error("JSON parse error: missing bool field '" + key + "'");
    }
    pos += pattern.size();
    if (obj.compare(pos, 4, "true") == 0) return true;
    if (obj.compare(pos, 5, "false") == 0) return false;
    throw std::runtime_error("JSON parse error: invalid boolean for '" + key + "'");
}

static std::string extractBlock(const std::string& src, const std::string& key, char openBr, char closeBr) {
    std::string pattern = "\"" + key + "\": ";
    std::size_t pos = src.find(pattern);
    if (pos == std::string::npos) {
        throw std::runtime_error("JSON parse error: missing section '" + key + "'");
    }
    std::size_t start = src.find(openBr, pos + pattern.size());
    if (start == std::string::npos) {
        throw std::runtime_error("JSON parse error: malformed section '" + key + "'");
    }
    int depth = 0;
    bool inQuotes = false;
    for (std::size_t i = start; i < src.size(); ++i) {
        if (src[i] == '"' && (i == 0 || src[i - 1] != '\\')) {
            inQuotes = !inQuotes;
        }
        if (!inQuotes) {
            if (src[i] == openBr) depth++;
            else if (src[i] == closeBr) {
                depth--;
                if (depth == 0) {
                    return src.substr(start, i - start + 1);
                }
            }
        }
    }
    throw std::runtime_error("JSON parse error: unclosed section '" + key + "'");
}

static std::vector<std::string> splitObjectsInArray(const std::string& arrayStr) {
    std::vector<std::string> items;
    int depth = 0;
    bool inQuotes = false;
    std::size_t objStart = std::string::npos;

    for (std::size_t i = 0; i < arrayStr.size(); ++i) {
        if (arrayStr[i] == '"' && (i == 0 || arrayStr[i - 1] != '\\')) {
            inQuotes = !inQuotes;
        }
        if (!inQuotes) {
            if (arrayStr[i] == '{') {
                if (depth == 0) objStart = i;
                depth++;
            }
            else if (arrayStr[i] == '}') {
                depth--;
                if (depth == 0 && objStart != std::string::npos) {
                    items.push_back(arrayStr.substr(objStart, i - objStart + 1));
                    objStart = std::string::npos;
                }
            }
        }
    }
    return items;
}

static std::vector<int> parseIntArray(const std::string& arrayStr) {
    std::vector<int> result;
    std::string inner = arrayStr.substr(1, arrayStr.size() - 2);
    std::istringstream iss(inner);
    std::string token;
    while (std::getline(iss, token, ',')) {
        std::size_t first = token.find_first_not_of(" \t\r\n");
        if (first == std::string::npos) continue;
        std::size_t last = token.find_last_not_of(" \t\r\n");
        result.push_back(std::stoi(token.substr(first, last - first + 1)));
    }
    return result;
}

static std::vector<std::string> parseStringArray(const std::string& arrayStr) {
    std::vector<std::string> result;
    bool inQuotes = false;
    std::string current;
    for (std::size_t i = 0; i < arrayStr.size(); ++i) {
        if (arrayStr[i] == '\\' && inQuotes && i + 1 < arrayStr.size()) {
            current += arrayStr[i + 1];
            i++;
        }
        else if (arrayStr[i] == '"') {
            if (inQuotes) {
                result.push_back(current);
                current.clear();
            }
            inQuotes = !inQuotes;
        }
        else if (inQuotes) {
            current += arrayStr[i];
        }
    }
    return result;
}



std::string GameSaver::serializeToJson(const GameMemento& memento) {
    std::ostringstream out;
    out << "{\n";

    out << "  \"unitsData\": [\n";
    const auto& units = memento.getUnitsData();
    for (std::size_t i = 0; i < units.size(); ++i) {
        const auto& u = units[i];
        out << "    {\"id\": " << u.id
            << ", \"type\": \"" << escapeStr(u.type) << "\""
            << ", \"currentHp\": " << u.currentHp
            << ", \"maxHp\": " << u.maxHp
            << ", \"armor\": " << u.armor
            << ", \"attack\": " << u.attack
            << ", \"x\": " << u.x
            << ", \"y\": " << u.y
            << ", \"state\": \"" << escapeStr(u.state) << "\"}";
        if (i + 1 < units.size()) out << ",";
        out << "\n";
    }
    out << "  ],\n";

    const auto& base = memento.getBaseData();
    out << "  \"baseData\": {\n"
        << "    \"x\": " << base.x << ",\n"
        << "    \"y\": " << base.y << ",\n"
        << "    \"currentHp\": " << base.currentHp << ",\n"
        << "    \"maxHp\": " << base.maxHp << ",\n"
        << "    \"armor\": " << base.armor << ",\n"
        << "    \"resources\": " << base.resources << ",\n"
        << "    \"maxUnits\": " << base.maxUnits << ",\n"
        << "    \"ownedUnitIDs\": [";
    for (std::size_t i = 0; i < base.ownedUnitIDs.size(); ++i) {
        out << base.ownedUnitIDs[i] << (i + 1 < base.ownedUnitIDs.size() ? ", " : "");
    }
    out << "],\n    \"buildings\": [\n";
    for (std::size_t i = 0; i < base.buildings.size(); ++i) {
        const auto& b = base.buildings[i];
        out << "      {\"id\": " << b.id
            << ", \"type\": \"" << escapeStr(b.type) << "\""
            << ", \"x\": " << b.x
            << ", \"y\": " << b.y
            << ", \"level\": " << b.level << "}";
        if (i + 1 < base.buildings.size()) out << ",";
        out << "\n";
    }
    out << "    ],\n    \"completedResearches\": [";
    for (std::size_t i = 0; i < base.completedResearches.size(); ++i) {
        out << "\"" << escapeStr(base.completedResearches[i]) << "\""
            << (i + 1 < base.completedResearches.size() ? ", " : "");
    }
    out << "]\n  },\n";

    const auto& map = memento.getMapData();
    out << "  \"mapData\": {\n"
        << "    \"width\": " << map.width << ",\n"
        << "    \"height\": " << map.height << ",\n"
        << "    \"terrainTypes\": [\n";
    for (int y = 0; y < map.height; ++y) {
        out << "      [";
        for (int x = 0; x < map.width; ++x) {
            out << map.terrainTypes[y][x] << (x + 1 < map.width ? ", " : "");
        }
        out << "]" << (y + 1 < map.height ? "," : "") << "\n";
    }
    out << "    ]\n  },\n";

    out << "  \"neutralObjectsData\": [\n";
    const auto& objects = memento.getNeutralObjectsData();
    for (std::size_t i = 0; i < objects.size(); ++i) {
        const auto& obj = objects[i];
        out << "    {\"type\": \"" << escapeStr(obj.type) << "\""
            << ", \"x\": " << obj.x
            << ", \"y\": " << obj.y
            << ", \"isUsed\": " << (obj.isUsed ? "true" : "false")
            << ", \"paramValue\": " << obj.paramValue << "}";
        if (i + 1 < objects.size()) out << ",";
        out << "\n";
    }
    out << "  ],\n";

    const auto& prog = memento.getGameProgressData();
    out << "  \"gameProgressData\": {\n"
        << "    \"turnNumber\": " << prog.turnNumber << ",\n"
        << "    \"activeMission\": \"" << escapeStr(prog.activeMission) << "\",\n"
        << "    \"productionQueue\": [";
    for (std::size_t i = 0; i < prog.productionQueue.size(); ++i) {
        out << "\"" << escapeStr(prog.productionQueue[i]) << "\""
            << (i + 1 < prog.productionQueue.size() ? ", " : "");
    }
    out << "]\n  }\n}";

    return out.str();
}

void GameSaver::save(const GameEngine& engine, const std::string& filename) {
    if (filename.empty()) {
        throw std::invalid_argument("Error: save filename cannot be empty");
    }

    GameMemento memento = engine.createMemento();
    std::string jsonPayload = serializeToJson(memento);
    uint32_t crc = GameMemento::calculateCRC32(jsonPayload);
    memento.setChecksum(crc);


    
    std::ofstream file(filename, std::ios::out | std::ios::binary | std::ios::trunc);
    if (!file.is_open()) {
        throw std::runtime_error("Error: failed to open file for saving: '" + filename + "'");
    }
    file << FileValidator::EXPECTED_SIGNATURE << "\n"
        << "VERSION " << memento.getVersion() << "\n"
        << "CRC32 " << crc << "\n"
        << jsonPayload;
    file.flush();
    if (file.fail()) {
        throw std::runtime_error("Error: failed while writing save file: '" + filename + "'");
    }
}



GameMemento GameLoader::deserializeFromJson(const std::string& jsonStr, int version, uint32_t checksum) {
    std::vector<UnitData> units;
    std::string unitsArr = extractBlock(jsonStr, "unitsData", '[', ']');
    for (const auto& objStr : splitObjectsInArray(unitsArr)) {
        UnitData u;
        u.id = extractIntField(objStr, "id");
        u.type = extractStringField(objStr, "type");
        u.currentHp = extractIntField(objStr, "currentHp");
        u.maxHp = extractIntField(objStr, "maxHp");
        u.armor = extractIntField(objStr, "armor");
        u.attack = extractIntField(objStr, "attack");
        u.x = extractIntField(objStr, "x");
        u.y = extractIntField(objStr, "y");
        u.state = extractStringField(objStr, "state");
        units.push_back(u);
    }

    BaseData base;
    std::string baseObj = extractBlock(jsonStr, "baseData", '{', '}');
    base.x = extractIntField(baseObj, "x");
    base.y = extractIntField(baseObj, "y");
    base.currentHp = extractIntField(baseObj, "currentHp");
    base.maxHp = extractIntField(baseObj, "maxHp");
    base.armor = extractIntField(baseObj, "armor");
    base.resources = extractIntField(baseObj, "resources");
    base.maxUnits = static_cast<std::size_t>(extractIntField(baseObj, "maxUnits"));
    base.ownedUnitIDs = parseIntArray(extractBlock(baseObj, "ownedUnitIDs", '[', ']'));

    std::string buildingsArr = extractBlock(baseObj, "buildings", '[', ']');
    for (const auto& bStr : splitObjectsInArray(buildingsArr)) {
        BuildingData b;
        b.id = extractIntField(bStr, "id");
        b.type = extractStringField(bStr, "type");
        b.x = extractIntField(bStr, "x");
        b.y = extractIntField(bStr, "y");
        b.level = extractIntField(bStr, "level");
        base.buildings.push_back(b);
    }
    base.completedResearches = parseStringArray(extractBlock(baseObj, "completedResearches", '[', ']'));

    MapData map;
    std::string mapObj = extractBlock(jsonStr, "mapData", '{', '}');
    map.width = extractIntField(mapObj, "width");
    map.height = extractIntField(mapObj, "height");
    std::string rowsBlock = extractBlock(mapObj, "terrainTypes", '[', ']');

    std::size_t pos = 1;
    while (pos < rowsBlock.size()) {
        std::size_t rowStart = rowsBlock.find('[', pos);
        if (rowStart == std::string::npos) break;
        std::size_t rowEnd = rowsBlock.find(']', rowStart);
        if (rowEnd == std::string::npos) {
            throw std::runtime_error("JSON parse error: unclosed terrain row");
        }
        map.terrainTypes.push_back(parseIntArray(rowsBlock.substr(rowStart, rowEnd - rowStart + 1)));
        pos = rowEnd + 1;
    }
    if (static_cast<int>(map.terrainTypes.size()) != map.height) {
        throw std::runtime_error("JSON parse error: terrainTypes row count mismatch");
    }

    std::vector<NeutralObjectData> objects;
    std::string objArr = extractBlock(jsonStr, "neutralObjectsData", '[', ']');
    for (const auto& itemStr : splitObjectsInArray(objArr)) {
        NeutralObjectData nod;
        nod.type = extractStringField(itemStr, "type");
        nod.x = extractIntField(itemStr, "x");
        nod.y = extractIntField(itemStr, "y");
        nod.isUsed = extractBoolField(itemStr, "isUsed");
        nod.paramValue = extractIntField(itemStr, "paramValue");
        objects.push_back(nod);
    }

    GameProgressData prog;
    std::string progObj = extractBlock(jsonStr, "gameProgressData", '{', '}');
    prog.turnNumber = extractIntField(progObj, "turnNumber");
    prog.activeMission = extractStringField(progObj, "activeMission");
    prog.productionQueue = parseStringArray(extractBlock(progObj, "productionQueue", '[', ']'));

    return GameMemento(std::move(units), std::move(base), std::move(map), std::move(objects), std::move(prog), version, checksum);
}

GameMemento GameLoader::load(const std::string& filename) {
    if (filename.empty()) {
        throw std::invalid_argument("Error: load filename cannot be empty");
    }

    std::ifstream file(filename, std::ios::in | std::ios::binary);
    if (!file.is_open()) {
        throw std::runtime_error("Error: save file not found or cannot be opened: '" + filename + "'");
    }

    if (!FileValidator::validateSignature(file)) {
        throw std::runtime_error("Validation failed: invalid file signature (expected GAME_SAVE_V1)");
    }

    int version = 0;
    if (!FileValidator::validateVersion(file, version)) {
        throw std::runtime_error("Validation failed: unsupported save file version");
    }

    uint32_t checksum = 0;
    std::string jsonPayload;
    if (!FileValidator::validateChecksum(file, checksum, jsonPayload)) {
        throw std::runtime_error("Validation failed: CRC32 checksum mismatch (save file is corrupted)");
    }

    return deserializeFromJson(jsonPayload, version, checksum);
}