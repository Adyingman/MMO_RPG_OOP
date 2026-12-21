#pragma once

#include <string>
#include <istream>
#include <cstdint>

class FileValidator {
public:
    static constexpr const char* EXPECTED_SIGNATURE = "GAME_SAVE_V1";
    static constexpr int EXPECTED_VERSION = 1;

    static bool validate(const std::string& filename);
    static bool validateSignature(std::istream& is);
    static bool validateVersion(std::istream& is, int& outVersion);
    static bool validateChecksum(std::istream& is, uint32_t& outChecksum, std::string& outPayload);
};