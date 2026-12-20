#pragma once

#include "LogEvent.hpp"
#include "LogFormatter.hpp"
#include <string>
#include <memory>
#include <fstream>

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const LogEvent& event) = 0;
    virtual void writeRaw(const std::string& formattedLine) = 0;
    virtual void setFormatter(std::shared_ptr<ILogFormatter> formatter) = 0;
};



class NullLogger : public ILogger {
public:
    void log(const LogEvent& event) override;
    void writeRaw(const std::string& formattedLine) override;
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
};



class ConsoleLogger : public ILogger {
private:
    std::shared_ptr<ILogFormatter> formatter_;
public:
    explicit ConsoleLogger(std::shared_ptr<ILogFormatter> formatter = std::make_shared<TextFormatter>());
    void log(const LogEvent& event) override;
    void writeRaw(const std::string& formattedLine) override;
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
};



class FileLogger : public ILogger {
private:
    std::string filename_;
    std::ofstream fileStream_;
    std::shared_ptr<ILogFormatter> formatter_;

public:
    explicit FileLogger(const std::string& filename,
        std::shared_ptr<ILogFormatter> formatter = std::make_shared<TextFormatter>());
    ~FileLogger() override;

    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;

    void log(const LogEvent& event) override;
    void writeRaw(const std::string& formattedLine) override;
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
    const std::string& getFilename() const;
};