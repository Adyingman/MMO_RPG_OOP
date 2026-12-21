#include "LoggingProxy.hpp"
#include <stdexcept>
#include <algorithm>
#include <cctype>

LoggingProxy::LoggingProxy()
    : formatter_(std::make_shared<TextFormatter>()) {
    currentLogger_ = std::make_unique<ConsoleLogger>(formatter_);
}

void LoggingProxy::log(const LogEvent& event) {
    if (currentLogger_ && formatter_) {
        std::string formatted = formatter_->format(event);
        currentLogger_->writeRaw(formatted);
    }
}

void LoggingProxy::writeRaw(const std::string& formattedLine) {
    if (currentLogger_) {
        currentLogger_->writeRaw(formattedLine);
    }
}

void LoggingProxy::setLogger(std::unique_ptr<ILogger> newLogger) {
    if (!newLogger) {
        throw std::invalid_argument("Error: new logger cannot be null");
    }
    newLogger->setFormatter(formatter_);
    currentLogger_ = std::move(newLogger);
}

void LoggingProxy::setFormatter(std::shared_ptr<ILogFormatter> newFormatter) {
    if (!newFormatter) {
        throw std::invalid_argument("Error: new formatter cannot be null");
    }
    formatter_ = std::move(newFormatter);
    if (currentLogger_) {
        currentLogger_->setFormatter(formatter_);
    }
}

void LoggingProxy::setLoggerFromString(const std::string& type, const std::string& filename) {
    std::string lower = type;
    std::transform(lower.begin(), lower.end(), lower.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    if (lower == "console") {
        setLogger(std::make_unique<ConsoleLogger>(formatter_));
    }
    else if (lower == "file") {
        setLogger(std::make_unique<FileLogger>(filename, formatter_));
    }
    else if (lower == "null") {
        setLogger(std::make_unique<NullLogger>());
    }
    else {
        throw std::invalid_argument("Error: unknown logger type '" + type + "'. Supported: console, file, null");
    }
}

void LoggingProxy::setFormatterFromString(const std::string& formatType) {
    setFormatter(createFormatter(formatType));
}