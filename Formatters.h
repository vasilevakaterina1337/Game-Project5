#pragma once
#include <memory>
#include <string>
#include <sstream>
#include <algorithm>
#include "LogEvent.h"

class ILogFormatter {
public:
    virtual ~ILogFormatter() = default;
    virtual std::string format(const LogEvent& event) = 0;
};

class TextFormatter : public ILogFormatter {
public:
    std::string format(const LogEvent& e) override {
        std::string time = e.timestamp;
        std::replace(time.begin(), time.end(), 'T', ' ');
        return "[" + time + "] [" + LogEvent::levelToString(e.level) + "] [" + e.source + "] " + e.message;
    }
};

class JsonFormatter : public ILogFormatter {
private:
    std::string escape(const std::string& s) const {
        std::string res;
        for (char c : s) {
            switch (c) {
            case '"':  res += "\\\""; break;
            case '\\': res += "\\\\"; break;
            case '\n': res += "\\n";  break;
            case '\r': res += "\\r";  break;
            case '\t': res += "\\t";  break;
            default:   res += c;      break;
            }
        }
        return res;
    }
public:
    std::string format(const LogEvent& e) override {
        return "{\"timestamp\": \"" + e.timestamp +
            "\", \"level\": \"" + LogEvent::levelToString(e.level) +
            "\", \"source\": \"" + escape(e.source) +
            "\", \"message\": \"" + escape(e.message) + "\"}";
    }
};

class CsvFormatter : public ILogFormatter {
private:
    std::string escape(const std::string& s) const {
        std::string res = s;
        std::replace(res.begin(), res.end(), ';', ' ');
        std::replace(res.begin(), res.end(), '\n', ' ');
        std::replace(res.begin(), res.end(), '\r', ' ');
        return res;
    }
public:
    std::string format(const LogEvent& e) override {
        std::string time = e.timestamp;
        std::replace(time.begin(), time.end(), 'T', ' ');
        return time + ";" + LogEvent::levelToString(e.level) + ";" + escape(e.source) + ";" + escape(e.message);
    }
};

inline std::shared_ptr<ILogFormatter> createFormatter(const std::string& type) {
    if (type == "json") return std::make_shared<JsonFormatter>();
    if (type == "csv") return std::make_shared<CsvFormatter>();
    return std::make_shared<TextFormatter>();
}