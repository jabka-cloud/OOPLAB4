#pragma once
#include <string>

struct LogEvent {
    std::string timestamp;
    std::string level;
    std::string source;
    std::string message;

    LogEvent(std::string lvl, std::string src, std::string msg, std::string ts = "");
    static std::string getCurrentTimestamp();
};
