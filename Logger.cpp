#include "Logger.hpp"
#include <iostream>
#include <stdexcept>

void NullLogger::log(const LogEvent& /*event*/) {
    // Ничего не делает
}

void NullLogger::writeRaw(const std::string& /*formattedLine*/) {
    // Ничего не делает
}

void NullLogger::setFormatter(std::shared_ptr<ILogFormatter> /*formatter*/) {
    // Ничего не делает
}



ConsoleLogger::ConsoleLogger(std::shared_ptr<ILogFormatter> formatter)
    : formatter_(std::move(formatter)) {
    if (!formatter_) {
        formatter_ = std::make_shared<TextFormatter>();
    }
}

void ConsoleLogger::log(const LogEvent& event) {
    writeRaw(formatter_->format(event));
}

void ConsoleLogger::writeRaw(const std::string& formattedLine) {
    std::cout << formattedLine << "\n";
}

void ConsoleLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    if (!formatter) {
        throw std::invalid_argument("Error: formatter cannot be null");
    }
    formatter_ = std::move(formatter);
}



FileLogger::FileLogger(const std::string& filename, std::shared_ptr<ILogFormatter> formatter)
    : filename_(filename), formatter_(std::move(formatter)) {
    if (filename_.empty()) {
        throw std::invalid_argument("Error: log filename cannot be empty");
    }
    if (!formatter_) {
        formatter_ = std::make_shared<TextFormatter>();
    }

    fileStream_.open(filename_, std::ios::out | std::ios::app);
    if (!fileStream_.is_open()) {
        throw std::runtime_error("Error: failed to open log file '" + filename_ + "'");
    }
}

FileLogger::~FileLogger() {
    if (fileStream_.is_open()) {
        fileStream_.flush();
        fileStream_.close();
    }
}

void FileLogger::log(const LogEvent& event) {
    writeRaw(formatter_->format(event));
}

void FileLogger::writeRaw(const std::string& formattedLine) {
    if (!fileStream_.is_open()) {
        throw std::runtime_error("Error: log file is not open");
    }
    fileStream_ << formattedLine << "\n";
    fileStream_.flush();
    if (fileStream_.fail()) {
        throw std::runtime_error("Error: failed while writing to log file '" + filename_ + "'");
    }
}

void FileLogger::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    if (!formatter) {
        throw std::invalid_argument("Error: formatter cannot be null");
    }
    formatter_ = std::move(formatter);
}

const std::string& FileLogger::getFilename() const {
    return filename_;
}