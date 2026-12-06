#pragma once
#include "Unit.h"
#include "Loggers.h"
#include <algorithm>
#include <sstream>

class CombatSystem {
public:
    int calculateDamage(const Unit& attacker, const Unit& target, std::shared_ptr<LoggingProxy> logger = nullptr) const {
        int raw = attacker.getAttack();
        int dmg = (std::max)(0, raw - target.getArmor());

        if (logger) {
            std::ostringstream ss;
            ss << "Unit " << attacker.getName() << " deals " << dmg
                << " damage to " << target.getName()
                << " (raw: " << raw << ", armor: " << target.getArmor() << ")";
            logger->log(LogEvent(LogLevel::INFO_LEVEL, "COMBAT", ss.str()));
        }
        return dmg;
    }
};