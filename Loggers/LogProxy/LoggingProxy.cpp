#include "LoggingProxy.h"
#include "Loggers.h"
#include "Formatters.h"

LoggingProxy::LoggingProxy(std::unique_ptr<ILogger> logger, std::shared_ptr<ILogFormatter> formatter)
    : formatter_(formatter ? std::move(formatter) : std::make_shared<TextFormatter>()) {
    currentLogger_ = logger ? std::move(logger) : std::make_unique<ConsoleLogger>(formatter_);
    currentLogger_->setFormatter(formatter_);
}

void LoggingProxy::log(const LogEvent& event) {
    if (currentLogger_) {
        currentLogger_->log(event);
    }
}

void LoggingProxy::setLogger(std::unique_ptr<ILogger> logger) {
    if (!logger) return;
    currentLogger_ = std::move(logger);
    currentLogger_->setFormatter(formatter_);
}

void LoggingProxy::setFormatter(std::shared_ptr<ILogFormatter> formatter) {
    if (!formatter) return;
    formatter_ = std::move(formatter);
    if (currentLogger_) {
        currentLogger_->setFormatter(formatter_);
    }
}

bool LoggingProxy::setLoggerFromString(const std::string& type, const std::string& filename) {
    if (type == "console") {
        setLogger(std::make_unique<ConsoleLogger>(formatter_));
        return true;
    }
    if (type == "null") {
        setLogger(std::make_unique<NullLogger>());
        return true;
    }
    if (type == "file") {
        try {
            auto fileLogger = std::make_unique<FileLogger>(filename, formatter_);
            setLogger(std::move(fileLogger));
            return true;
        } catch (...) {
            return false;
        }
    }
    return false;
}

bool LoggingProxy::setFormatterFromString(const std::string& type) {
    auto fmt = createFormatter(type);
    if (!fmt) return false;
    setFormatter(std::move(fmt));
    return true;
}
