#pragma once
#include <iostream>
#include <fstream>
#include <memory>
#include <stdexcept>
#include "LogEvent.h"
#include "Formatters.h"

class ILogger {
public:
    virtual ~ILogger() = default;
    virtual void log(const LogEvent& event) = 0;
    virtual void setFormatter(std::shared_ptr<ILogFormatter> f) = 0;
};

class NullLogger : public ILogger {
public:
    void log(const LogEvent&) override {}
    void setFormatter(std::shared_ptr<ILogFormatter>) override {}
};

class ConsoleLogger : public ILogger {
    std::shared_ptr<ILogFormatter> formatter;
public:
    ConsoleLogger(std::shared_ptr<ILogFormatter> f = std::make_shared<TextFormatter>()) : formatter(f) {}
    void setFormatter(std::shared_ptr<ILogFormatter> f) override { formatter = f; }
    void log(const LogEvent& e) override {
        std::cout << formatter->format(e) << "\n";
    }
};

class FileLogger : public ILogger {
    std::ofstream file; 
    std::shared_ptr<ILogFormatter> formatter;
public:
    FileLogger(const std::string& filename, std::shared_ptr<ILogFormatter> f = std::make_shared<TextFormatter>())
        : file(filename, std::ios::app), formatter(f) {
        if (!file.is_open()) {
            throw std::runtime_error("Не удалось открыть файл лога: " + filename);
        }
    }
    void setFormatter(std::shared_ptr<ILogFormatter> f) override { formatter = f; }

    void log(const LogEvent& e) override {
        if (file.is_open()) {
            file << formatter->format(e) << "\n";
            if (!file.good()) {
                std::cerr << "[Ошибка логирования] Не удалось записать в файл: " << e.message << "\n";
            }
        }
    }

    ~FileLogger() override {
        if (file.is_open()) file.close();
    }
};

class LoggingProxy : public ILogger {
    std::unique_ptr<ILogger> currentLogger;
    std::shared_ptr<ILogFormatter> formatter;
public:
    LoggingProxy() : currentLogger(std::make_unique<ConsoleLogger>()), formatter(std::make_shared<TextFormatter>()) {}

    void setLogger(std::unique_ptr<ILogger> l) {
        currentLogger = std::move(l);
        if (currentLogger) currentLogger->setFormatter(formatter);
    }

    void setFormatter(std::shared_ptr<ILogFormatter> f) override {
        formatter = f;
        if (currentLogger) currentLogger->setFormatter(formatter);
    }

    void setLoggerFromString(const std::string& type, const std::string& filename = "game.log") {
        try {
            if (type == "console") {
                setLogger(std::make_unique<ConsoleLogger>());
            }
            else if (type == "file") {
                setLogger(std::make_unique<FileLogger>(filename));
            }
            else if (type == "null") {
                setLogger(std::make_unique<NullLogger>());
            }
            else {
                std::cout << "[Логгер] Неизвестный тип логгера: " << type << "\n";
            }
        }
        catch (const std::exception& e) {
            std::cerr << "[Ошибка логирования] " << e.what() << "\n";
            std::cerr << "[Логгер] Переключение на консоль, чтобы не потерять логи.\n";
            setLogger(std::make_unique<ConsoleLogger>());
        }
    }

    void setFormatterFromString(const std::string& type) {
        setFormatter(createFormatter(type));
    }

    void log(const LogEvent& e) override {
        if (currentLogger) currentLogger->log(e);
    }
};