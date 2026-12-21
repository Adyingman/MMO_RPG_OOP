#include "FileValidator.hpp"
#include "GameMemento.hpp"
#include <fstream>
#include <sstream>

bool FileValidator::validateSignature(std::istream& is) {
    std::string sigLine;
    if (!std::getline(is, sigLine)) {
        return false;
    }
    if (!sigLine.empty() && sigLine.back() == '\r') {
        sigLine.pop_back();
    }
    return sigLine == EXPECTED_SIGNATURE;
}

bool FileValidator::validateVersion(std::istream& is, int& outVersion) {
    std::string verLine;
    if (!std::getline(is, verLine)) {
        return false;
    }
    if (!verLine.empty() && verLine.back() == '\r') {
        verLine.pop_back();
    }
    std::istringstream iss(verLine);
    std::string prefix;
    if (!(iss >> prefix >> outVersion) || prefix != "VERSION") {
        return false;
    }
    return outVersion == EXPECTED_VERSION;
}

bool FileValidator::validateChecksum(std::istream& is, uint32_t& outChecksum, std::string& outPayload) {
    std::string crcLine;
    if (!std::getline(is, crcLine)) {
        return false;
    }
    if (!crcLine.empty() && crcLine.back() == '\r') {
        crcLine.pop_back();
    }
    std::istringstream iss(crcLine);
    std::string prefix;
    if (!(iss >> prefix >> outChecksum) || prefix != "CRC32") {
        return false;
    }

    std::ostringstream payloadStream;
    payloadStream << is.rdbuf();
    outPayload = payloadStream.str();

    if (outPayload.empty()) {
        return false;
    }

    uint32_t actualCrc = GameMemento::calculateCRC32(outPayload);
    return actualCrc == outChecksum;
}

bool FileValidator::validate(const std::string& filename) {
    std::ifstream file(filename, std::ios::in | std::ios::binary);
    if (!file.is_open()) {
        return false;
    }

    int version = 0;
    uint32_t checksum = 0;
    std::string payload;

    return validateSignature(file) &&
        validateVersion(file, version) &&
        validateChecksum(file, checksum, payload);
}