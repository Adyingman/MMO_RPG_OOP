#pragma once 

#include <string>

struct LogEvent {
    std::string timestamp;
    std::string level;   // "INFO", "WARNING", "ERROR", "ALERT"
    std::string source;  // "USER", "UNIT:Swordsman", "BASE", "COMBAT", "ENV"
    std::string message;

    LogEvent(const std::string& lvl, const std::string& src, const std::string& msg);
    static std::string getCurrentTimestamp();
};