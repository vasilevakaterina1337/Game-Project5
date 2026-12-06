#pragma once
#include "Unit.h"
#include "GameField.h"
#include "GameData.h"
#include "Factories.h"
#include <vector>
#include <memory>
#include <algorithm>

class UnitManager {
    GameField& field;
    std::vector<std::shared_ptr<Unit>> units;
    int nextId = 1;

public:
    UnitManager(GameField& f) : field(f) {}

    void addExisting(std::shared_ptr<Unit> u) { units.push_back(u); }
    int allocateId() { return nextId++; }

    std::shared_ptr<Unit> getUnitById(int id) const {
        for (auto& u : units) if (u->getId() == id) return u;
        return nullptr;
    }

    const std::vector<std::shared_ptr<Unit>>& all() const { return units; }

    void removeUnit(int id) {
        units.erase(std::remove_if(units.begin(), units.end(),
            [&](const std::shared_ptr<Unit>& u) { return u->getId() == id; }), units.end());
    }

    std::vector<UnitData> getUnitsData() const {
        std::vector<UnitData> data;
        for (const auto& u : units) {
            UnitData ud;
            ud.id = u->getId();
            ud.type = (int)u->getType();
            ud.health = u->getHealth();
            ud.attack = u->getAttack();
            ud.armor = u->getArmor();
            ud.x = u->getX();
            ud.y = u->getY();
            ud.currentOrder = u->getOrder();
            data.push_back(ud);
        }
        return data;
    }

    void restoreUnitsData(const std::vector<UnitData>& data) {
        units.clear();
        int maxId = 0;

        for (const auto& ud : data) {
            std::unique_ptr<UnitFactory> f;
            switch (ud.type) {
            case 1: f = std::make_unique<InfantryFactory>(); break;
            case 2: f = std::make_unique<ArcherFactory>(); break;
            case 3: f = std::make_unique<CavalryFactory>(); break;
            case 4: f = std::make_unique<WorkerFactory>(); break;
            case 5: f = std::make_unique<ScoutFactory>(); break;
            case 6: f = std::make_unique<TankFactory>(); break;
            case 7: f = std::make_unique<MedicFactory>(); break;
            default: continue;
            }

            auto unit = std::shared_ptr<Unit>(f->createUnit(ud.id).release());
            maxId = std::max(maxId, ud.id);

            int currentHp = unit->getHealth();
            if (ud.health < currentHp) {
                unit->takeDamage(currentHp - ud.health);
            }

            unit->setPosition(ud.x, ud.y);
            unit->setOrder(ud.currentOrder);
            units.push_back(unit);
            field.addUnit(unit, ud.x, ud.y);
        }
        nextId = maxId + 1;
    }
};