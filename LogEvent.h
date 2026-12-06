#pragma once
#include <string>
#include <chrono>
#include <ctime>
#include <sstream>

enum class LogLevel {
    INFO_LEVEL,
    WARNING_LEVEL,
    ERROR_LEVEL,
    ALERT_LEVEL
};

class LogEvent {
public:
    std::string timestamp;
    LogLevel level;
    std::string source;
    std::string message;

    LogEvent(LogLevel l, std::string src, std::string msg)
        : level(l), source(src), message(msg) {
        timestamp = getCurrentTimestamp();
    }

    LogEvent(std::string time, LogLevel l, std::string src, std::string msg)
        : timestamp(time), level(l), source(src), message(msg) {
    }

    static std::string getCurrentTimestamp() {
        auto now = std::chrono::system_clock::now();
        std::time_t t = std::chrono::system_clock::to_time_t(now);
        char buf[100];
#ifdef _WIN32
        struct tm timeinfo;
        localtime_s(&timeinfo, &t);
        std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%S", &timeinfo);
#else
        std::strftime(buf, sizeof(buf), "%Y-%m-%dT%H:%M:%S", std::localtime(&t));
#endif
        return std::string(buf);
    }

    static std::string levelToString(LogLevel l) {
        switch (l) {
        case LogLevel::INFO_LEVEL: return "INFO";
        case LogLevel::WARNING_LEVEL: return "WARNING";
        case LogLevel::ERROR_LEVEL: return "ERROR";
        case LogLevel::ALERT_LEVEL: return "ALERT";
        }
        return "UNKNOWN";
    }
};