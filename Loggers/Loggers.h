#pragma once
#include <fstream>
#include <memory>
#include <string>
#include "ILogger.h"

class ConsoleLogger : public ILogger {
private:
    std::shared_ptr<ILogFormatter> formatter_;
public:
    explicit ConsoleLogger(std::shared_ptr<ILogFormatter> formatter);
    void log(const LogEvent& event) override;
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
};

class FileLogger : public ILogger {
private:
    std::ofstream file_;
    std::string filename_;
    std::shared_ptr<ILogFormatter> formatter_;
public:
    FileLogger(const std::string& filename, std::shared_ptr<ILogFormatter> formatter);
    ~FileLogger() override;

    FileLogger(const FileLogger&) = delete;
    FileLogger& operator=(const FileLogger&) = delete;

    bool isOpen() const { return file_.is_open(); }
    void log(const LogEvent& event) override;
    void setFormatter(std::shared_ptr<ILogFormatter> formatter) override;
};

class NullLogger : public ILogger {
public:
    void log(const LogEvent&) override {}
    void setFormatter(std::shared_ptr<ILogFormatter>) override {}
};
