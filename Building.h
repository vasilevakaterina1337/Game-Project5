#pragma once
#include <string>
#include <iostream>
#include <sstream>
#include <memory>
#include "Loggers.h"

class Building {
protected:
    std::string type;
    int hp;
    int progress;
    int x, y;
    std::shared_ptr<ILogger> logger;

public:
    Building(std::string t, int x, int y) : type(t), hp(100), progress(0), x(x), y(y) {}
    virtual ~Building() = default;

    void setLogger(std::shared_ptr<ILogger> l) { logger = l; }

    virtual void update() {
        if (progress < 100) {
            progress += 10;
            if (logger) {
                std::ostringstream ss;
                ss << "Building " << type << " at (" << x << "," << y << ") progress: " << progress << "%";
                logger->log(LogEvent(LogLevel::INFO_LEVEL, "BASE", ss.str()));
            }
            if (progress >= 100 && logger) {
                std::ostringstream ss;
                ss << "Building " << type << " at (" << x << "," << y << ") is complete!";
                logger->log(LogEvent(LogLevel::INFO_LEVEL, "BASE", ss.str()));
            }
        }
    }

    virtual void produce() {
        if (logger) {
            std::ostringstream ss;
            ss << "Building " << type << " produces a unit";
            logger->log(LogEvent(LogLevel::INFO_LEVEL, "BASE", ss.str()));
        }
    }

    std::string getType() const { return type; }
    int getProgress() const { return progress; }
    int getX() const { return x; }
    int getY() const { return y; }
    void setProgress(int p) { progress = p; }
    virtual void print(std::ostream& os) const {
        os << type << " at (" << x << "," << y << ")";
    }
};

inline std::ostream& operator<<(std::ostream& os, const Building& b) {
    b.print(os);
    return os;
}

class Barracks : public Building {
public:
    Barracks(int x, int y) : Building("barracks", x, y) {}
    void produce() override {
        if (logger) {
            std::ostringstream ss;
            ss << "Barracks produces infantry";
            logger->log(LogEvent(LogLevel::INFO_LEVEL, "BASE", ss.str()));
        }
    }
};

class Laboratory : public Building {
public:
    Laboratory(int x, int y) : Building("lab", x, y) {}
    void produce() override {
        if (logger) {
            std::ostringstream ss;
            ss << "Laboratory researches technology";
            logger->log(LogEvent(LogLevel::INFO_LEVEL, "BASE", ss.str()));
        }
    }
};

class Warehouse : public Building {
public:
    Warehouse(int x, int y) : Building("warehouse", x, y) {}
};

class PowerPlant : public Building {
public:
    PowerPlant(int x, int y) : Building("powerplant", x, y) {}
};

class Hospital : public Building {
public:
    Hospital(int x, int y) : Building("hospital", x, y) {}
};