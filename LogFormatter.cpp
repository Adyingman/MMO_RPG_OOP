#include "LogFormatter.hpp"
#include <sstream>
#include <stdexcept>
#include <algorithm>
#include <cctype>

std::string TextFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << "[" << event.timestamp << "] [" << event.level << "] [" << event.source << "] " << event.message;
    return oss.str();
}

std::string TextFormatter::getFormatName() const {
    return "text";
}



std::string JsonFormatter::escapeJson(const std::string& input) {
    std::ostringstream oss;
    for (char c : input) {
        switch (c) {
        case '"':  oss << "\\\""; break;
        case '\\': oss << "\\\\"; break;
        case '\n': oss << "\\n";  break;
        case '\r': oss << "\\r";  break;
        case '\t': oss << "\\t";  break;
        default:   oss << c;      break;
        }
    }
    return oss.str();
}

std::string JsonFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << "{\"timestamp\": \"" << escapeJson(event.timestamp) << "\", "
        << "\"level\": \"" << escapeJson(event.level) << "\", "
        << "\"source\": \"" << escapeJson(event.source) << "\", "
        << "\"message\": \"" << escapeJson(event.message) << "\"}";
    return oss.str();
}

std::string JsonFormatter::getFormatName() const {
    return "json";
}



std::string CsvFormatter::sanitizeCsv(const std::string& input) {
    std::string result = input;
    for (char& c : result) {
        if (c == ';' || c == '\n' || c == '\r') {
            c = ' ';
        }
    }
    return result;
}

std::string CsvFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << sanitizeCsv(event.timestamp) << ";"
        << sanitizeCsv(event.level) << ";"
        << sanitizeCsv(event.source) << ";"
        << sanitizeCsv(event.message);
    return oss.str();
}

std::string CsvFormatter::getFormatName() const {
    return "csv";
}

std::shared_ptr<ILogFormatter> createFormatter(const std::string& type) {
    std::string lower = type;
    std::transform(lower.begin(), lower.end(), lower.begin(),
        [](unsigned char c) { return static_cast<char>(std::tolower(c)); });

    if (lower == "text") {
        return std::make_shared<TextFormatter>();
    }
    if (lower == "json") {
        return std::make_shared<JsonFormatter>();
    }
    if (lower == "csv") {
        return std::make_shared<CsvFormatter>();
    }
    throw std::invalid_argument("Error: unknown log format '" + type + "'. Supported: text, json, csv");
}