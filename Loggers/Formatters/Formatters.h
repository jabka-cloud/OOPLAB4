#pragma once
#include <memory>
#include <string>
#include "ILogFormatter.h"

class TextFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& event) const override;
};

class JsonFormatter : public ILogFormatter {
private:
    static std::string escapeJson(const std::string& str);
public:
    std::string format(const LogEvent& event) const override;
};

class CsvFormatter : public ILogFormatter {
private:
    static std::string sanitizeCsv(const std::string& str);
public:
    std::string format(const LogEvent& event) const override;
};

std::shared_ptr<ILogFormatter> createFormatter(const std::string& type);
