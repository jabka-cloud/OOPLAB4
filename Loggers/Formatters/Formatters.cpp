#include "Formatters.h"
#include <sstream>
#include <stdexcept>

std::string TextFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << "[" << event.timestamp << "] [" << event.level << "] [" << event.source << "] " << event.message;
    return oss.str();
}

std::string JsonFormatter::escapeJson(const std::string& str) {
    std::ostringstream oss;
    for (char c : str) {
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
    oss << "{\"timestamp\":\"" << escapeJson(event.timestamp)
        << "\",\"level\":\"" << escapeJson(event.level)
        << "\",\"source\":\"" << escapeJson(event.source)
        << "\",\"message\":\"" << escapeJson(event.message) << "\"}";
    return oss.str();
}

std::string CsvFormatter::sanitizeCsv(const std::string& str) {
    std::ostringstream oss;
    for (char c : str) {
        if (c == ';' || c == '\n' || c == '\r') {
            oss << ' ';
        } else {
            oss << c;
        }
    }
    return oss.str();
}

std::string CsvFormatter::format(const LogEvent& event) const {
    std::ostringstream oss;
    oss << sanitizeCsv(event.timestamp) << ";"
        << sanitizeCsv(event.level) << ";"
        << sanitizeCsv(event.source) << ";"
        << sanitizeCsv(event.message);
    return oss.str();
}

std::shared_ptr<ILogFormatter> createFormatter(const std::string& type) {
    if (type == "text") return std::make_shared<TextFormatter>();
    if (type == "json") return std::make_shared<JsonFormatter>();
    if (type == "csv")  return std::make_shared<CsvFormatter>();
    return nullptr;
}
