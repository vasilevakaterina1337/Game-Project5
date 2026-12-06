#pragma once
#include <vector>
#include <memory>
#include <algorithm>
#include <iostream>
#include <string>
#include <sstream>
#include "Unit.h"
#include "Building.h" 
#include "Loggers.h"
#include "GameData.h"

struct UnitEvent {
    enum Type { Created, Damaged, Destroyed } type;
    int unitId;
};

class IObserver {
public:
    virtual void onUnitEvent(const UnitEvent& event) = 0;
    virtual ~IObserver() = default;
};

class IObservable {
    std::vector<IObserver*> observers;
public:
    void subscribe(IObserver* obs) { observers.push_back(obs); }
    void notify(const UnitEvent& event) {
        for (auto obs : observers)
            obs->onUnitEvent(event);
    }
};

class Base : public IObserver {
private:
    int id;
    int health = 1000;
    size_t maxUnits = 10;
    std::vector<std::shared_ptr<Unit>> units;
    std::shared_ptr<ILogger> logger;

    int wood = 1000;
    int metal = 500;
    int energy = 200;
    std::vector<std::shared_ptr<Building>> buildings;

    int researchRemaining = 0;
    std::string researchName;

    void logInfo(const std::string& msg) {
        if (logger) logger->log(LogEvent(LogLevel::INFO_LEVEL, "BASE", msg));
    }
    void logWarning(const std::string& msg) {
        if (logger) logger->log(LogEvent(LogLevel::WARNING_LEVEL, "BASE", msg));
    }
    void logAlert(const std::string& msg) {
        if (logger) logger->log(LogEvent(LogLevel::ALERT_LEVEL, "BASE", msg));
    }

public:
    Base(int id) : id(id) {}

    void setLogger(std::shared_ptr<ILogger> l) { logger = l; }

    void onUnitEvent(const UnitEvent& event) override;
    bool addUnit(std::shared_ptr<Unit> unit);

    int getId() const { return id; }
    size_t getUnitCount() const { return units.size(); }
    const std::vector<std::shared_ptr<Unit>>& getUnits() const { return units; }

    int getWood() const { return wood; }
    int getMetal() const { return metal; }
    int getEnergy() const { return energy; }

    void addWood(int amount) {
        wood += amount;
        logInfo("Added " + std::to_string(amount) + " wood. Total: " + std::to_string(wood));
    }

    bool spendWood(int amount) {
        if (wood >= amount) {
            wood -= amount;
            logInfo("Spent " + std::to_string(amount) + " wood. Total: " + std::to_string(wood));
            return true;
        }
        logWarning("Not enough wood to spend " + std::to_string(amount));
        return false;
    }

    void addBuilding(std::shared_ptr<Building> b) {
        buildings.push_back(b);
        logInfo("Built " + b->getType());
    }

    void startResearch(const std::string& tech) {
        researchName = tech;
        researchRemaining = 3;
        logInfo("research '" + tech + "' started");
    }

    std::string getResearchName() const { return researchName; }
    int getResearchRemaining() const { return researchRemaining; }

    void printStats() const;
    BaseData getBaseData() const {
        BaseData data;
        data.wood = wood; data.metal = metal; data.energy = energy;
        data.health = health;
        data.maxUnits = maxUnits;
        data.currentUnits = units.size();
        data.researchName = researchName; data.researchRemaining = researchRemaining;
        for (auto& b : buildings) {
            data.buildings.push_back({ b->getType(), b->getX(), b->getY(), b->getProgress() });
        }
        return data;
    }
    void restoreBaseData(const BaseData& data) {
        std::vector<std::shared_ptr<Building>> newBuildings;

        for (const auto& bData : data.buildings) {
            std::shared_ptr<Building> b;
            if (bData.type == "barracks") b = std::make_shared<Barracks>(bData.x, bData.y);
            else if (bData.type == "lab") b = std::make_shared<Laboratory>(bData.x, bData.y);
            else if (bData.type == "warehouse") b = std::make_shared<Warehouse>(bData.x, bData.y);
            else if (bData.type == "powerplant") b = std::make_shared<PowerPlant>(bData.x, bData.y);
            else if (bData.type == "hospital") b = std::make_shared<Hospital>(bData.x, bData.y);
            else {
                logAlert("Unknown building type in save file: " + bData.type);
                throw std::runtime_error("Unknown building type: " + bData.type);
            }

             b->setProgress(bData.progress);
             newBuildings.push_back(b);
        }

        wood = data.wood;
        metal = data.metal;
        energy = data.energy;
        health = data.health;
        maxUnits = data.maxUnits;
        researchName = data.researchName;
        researchRemaining = data.researchRemaining;
        buildings = std::move(newBuildings); 
    }
};