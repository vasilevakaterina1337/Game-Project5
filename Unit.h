#pragma once
#include <string>
#include <memory>
#include <sstream>
#include <ostream>
#include "Attributes.h"
#include "Loggers.h"

enum class UnitType { Infantry, Archer, Cavalry, Worker, Scout, Tank, Medic };

class Unit;

inline std::ostream& operator<<(std::ostream& os, const Unit& u);

class Unit {
protected:
    int id;
    UnitType type;
    Health health;
    Armor armor;
    Attack attack;
    int x, y;
    int speed;
    bool isFlying;
    std::string currentOrder;
    std::shared_ptr<ILogger> logger;

public:
    Unit(int id, UnitType type, int hp, int arm, int atk, int spd, bool fly = false)
        : id(id), type(type), health(hp), armor(arm), attack(atk), x(0), y(0),
        speed(spd), isFlying(fly), currentOrder("none")
    {
    }

    virtual ~Unit() = default;

    void setLogger(std::shared_ptr<ILogger> l) { logger = l; }

    virtual void parse(const std::string& data) {
        std::istringstream ss(data);
        std::string token;
        while (ss >> token) {
            if (token == "ID:") {
                ss >> id;
            }
            else if (token == "HP:") {
                int hpVal;
                ss >> hpVal;
                int currentHp = health.getValue();
                if (hpVal > currentHp) health.increase(hpVal - currentHp);
                else if (hpVal < currentHp) health.decrease(currentHp - hpVal);
            }
            else if (token == "Pos:") {
                std::string posStr;
                ss >> posStr;
                size_t comma = posStr.find(',');
                if (comma != std::string::npos) {
                    x = std::stoi(posStr.substr(0, comma));
                    y = std::stoi(posStr.substr(comma + 1));
                }
            }
        }
    }

    virtual void move(int newX, int newY) {
        x = newX; y = newY;
        if (logger) {
            std::ostringstream ss;
            ss << "Unit " << *this << " moved to (" << x << "," << y << ")";
            logger->log(LogEvent(LogLevel::INFO_LEVEL, "UNIT", ss.str()));
        }
    }

    virtual void takeDamage(int damage) {
        health.decrease(damage);
    }

    virtual void heal(int amount) {
        health.increase(amount);
        if (logger) {
            std::ostringstream ss;
            ss << "Unit " << *this << " healed " << amount << " HP. HP left: " << health.getValue();
            logger->log(LogEvent(LogLevel::INFO_LEVEL, "UNIT", ss.str()));
        }
    }

    void setOrder(const std::string& order) { currentOrder = order; }
    std::string getOrder() const { return currentOrder; }

    int getId() const { return id; }
    UnitType getType() const { return type; }
    int getX() const { return x; }
    int getY() const { return y; }
    int getHealth() const { return health.getValue(); }
    int getArmor() const { return armor.getValue(); }
    int getAttack() const { return attack.getValue(); }
    bool getIsFlying() const { return isFlying; }
    bool isAlive() const { return !health.isZero(); }
    void setPosition(int nx, int ny) { x = nx; y = ny; }

    virtual std::string getName() const = 0;
    virtual std::unique_ptr<Unit> clone() const = 0;
};
class Infantry : public Unit {
public:
    Infantry(int id, int hp, int arm, int atk) : Unit(id, UnitType::Infantry, hp, arm, atk, 1) {}
    std::string getName() const override { return "Пехотинец"; }
    std::unique_ptr<Unit> clone() const override { return std::make_unique<Infantry>(*this); }
};

class Archer : public Unit {
public:
    Archer(int id, int hp, int arm, int atk) : Unit(id, UnitType::Archer, hp, arm, atk, 1) {}
    std::string getName() const override { return "Лучник"; }
    std::unique_ptr<Unit> clone() const override { return std::make_unique<Archer>(*this); }
};

class Cavalry : public Unit {
public:
    Cavalry(int id, int hp, int arm, int atk) : Unit(id, UnitType::Cavalry, hp, arm, atk, 3) {}
    std::string getName() const override { return "Кавалерия"; }
    std::unique_ptr<Unit> clone() const override { return std::make_unique<Cavalry>(*this); }
};

class Worker : public Unit {
public:
    Worker(int id, int hp, int arm, int atk) : Unit(id, UnitType::Worker, hp, arm, atk, 1) {}
    std::string getName() const override { return "Рабочий"; }
    std::unique_ptr<Unit> clone() const override { return std::make_unique<Worker>(*this); }
};

class Scout : public Unit {
public:
    Scout(int id, int hp, int arm, int atk) : Unit(id, UnitType::Scout, hp, arm, atk, 4) {}
    std::string getName() const override { return "Разведчик"; }
    std::unique_ptr<Unit> clone() const override { return std::make_unique<Scout>(*this); }
};

class Tank : public Unit {
public:
    Tank(int id, int hp, int arm, int atk) : Unit(id, UnitType::Tank, hp, arm, atk, 1) {}
    std::string getName() const override { return "Танк"; }
    std::unique_ptr<Unit> clone() const override { return std::make_unique<Tank>(*this); }
};

class Medic : public Unit {
public:
    Medic(int id, int hp, int arm, int atk) : Unit(id, UnitType::Medic, hp, arm, atk, 2) {}
    std::string getName() const override { return "Медик"; }
    std::unique_ptr<Unit> clone() const override { return std::make_unique<Medic>(*this); }
};

inline std::ostream& operator<<(std::ostream& os, const Unit& u) {
    os << u.getName() << " (ID=" << u.getId() << ")";
    return os;
}