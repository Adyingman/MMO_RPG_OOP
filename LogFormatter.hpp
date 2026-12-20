#pragma once 

#include "LogEvent.hpp"
#include <string>
#include <memory>

class ILogFormatter {
public:
    virtual ~ILogFormatter() = default;
    virtual std::string format(const LogEvent& event) const = 0;
    virtual std::string getFormatName() const = 0;
};

class TextFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
    std::string getFormatName() const override;
};

class JsonFormatter : public ILogFormatter {
private:
    static std::string escapeJson(const std::string& input);
public:
    std::string format(const LogEvent& event) const override;
    std::string getFormatName() const override;
};

class CsvFormatter : public ILogFormatter {
private:
    static std::string sanitizeCsv(const std::string& input);
public:
    std::string format(const LogEvent& event) const override;
    std::string getFormatName() const override;
};

std::shared_ptr<ILogFormatter> createFormatter(const std::string& type);