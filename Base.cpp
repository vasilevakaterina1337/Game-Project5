#include "Base.h"
#include <iostream>

void Base::onUnitEvent(const UnitEvent& event) {
    if (event.type == UnitEvent::Destroyed) {
        units.erase(std::remove_if(units.begin(), units.end(),
            [&](const std::shared_ptr<Unit>& u) {
                return u->getId() == event.unitId;
            }), units.end());
        logAlert("Unit ID=" + std::to_string(event.unitId) + " removed from Base (destroyed)");
    }
}

bool Base::addUnit(std::shared_ptr<Unit> unit) {
    if (units.size() < maxUnits) {
        units.push_back(unit);
        std::ostringstream ss;
        ss << "Added unit " << *unit << " to Base";
        logInfo(ss.str());
        return true;
    }
    else {
        std::ostringstream ss;
        ss << "Failed to add unit " << *unit << ": Base limit reached (" << maxUnits << ")";
        logWarning(ss.str());
        return false;
    }
}

void Base::printStats() const {
    std::cout << "\nСтатистка базы\n"
        << "Ресурсы:\n"
        << "  Дерево: " << wood << "\n"
        << "  Металл: " << metal << "\n"
        << "  Энергия: " << energy << "\n"
        << "Юниты: " << units.size() << "\n"
        << "Здания: " << buildings.size() << "\n";
    for (const auto& b : buildings) {
        std::cout << "  - " << b->getType() << " (Прогресс: " << b->getProgress() << "%)\n";
    }
    if (researchRemaining > 0) {
        std::cout << "Исследование: " << researchName << " (осталось " << researchRemaining << ")\n";
    }
    else {
        std::cout << "Исследование: нет активных\n";
    }
}