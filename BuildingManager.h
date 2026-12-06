#pragma once
#include "Building.h"
#include "Loggers.h"
#include <vector>
#include <memory>
#include <sstream>

class BuildingManager {
    std::vector<std::shared_ptr<Building>> buildings;
    std::shared_ptr<ILogger> logger;

public:
    void setLogger(std::shared_ptr<ILogger> l) {
        logger = l;
        for (auto& b : buildings) {
            b->setLogger(l);
        }
    }

    void add(std::shared_ptr<Building> b) {
        if (!b) {
            if (logger) logger->log(LogEvent(LogLevel::WARNING_LEVEL, "BASE", "Attempted to add null building"));
            return;
        }
        b->setLogger(logger);
        buildings.push_back(b);
        if (logger) {
            std::ostringstream ss;
            ss << "Added building " << *b;
            logger->log(LogEvent(LogLevel::INFO_LEVEL, "BASE", ss.str()));
        }
    }

    std::shared_ptr<Building> getById(int id) const {
        if (id >= 0 && id < (int)buildings.size()) return buildings[id];
        if (logger) {
            logger->log(LogEvent(LogLevel::WARNING_LEVEL, "BASE", "Building not found: index " + std::to_string(id)));
        }
        return nullptr;
    }

    const std::vector<std::shared_ptr<Building>>& all() const { return buildings; }

    void update() {
        for (auto& b : buildings) {
            if (b) {
                b->update();
            }
        }
    }
};