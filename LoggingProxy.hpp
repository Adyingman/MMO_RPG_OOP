#pragma once

#include "Logger.hpp"
#include <memory>
#include <string>

class LoggingProxy : public ILogger {
private:
    std::unique_ptr<ILogger> currentLogger_;
    std::shared_ptr<ILogFormatter> formatter_;

public:
    LoggingProxy();

    void log(const LogEvent& event) override;
    void writeRaw(const std::string& formattedLine) override;
    void setLogger(std::unique_ptr<ILogger> newLogger);
    void setFormatter(std::shared_ptr<ILogFormatter> newFormatter) override;

    void setLoggerFromString(const std::string& type, const std::string& filename = "game_log.txt");
    void setFormatterFromString(const std::string& formatType);
};