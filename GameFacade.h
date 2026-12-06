#pragma once
#include <memory>
#include <string>
#include "GameMediator.h"
#include "CommandHistory.h"
#include "Loggers.h"
#include "Handlers.h"
#include "Commands.h"
class Handler;

class GameFacade {
    std::shared_ptr<GameMediator> mediator;
    std::shared_ptr<Handler> chain;
    CommandHistory history;
    std::shared_ptr<Base> base;
    std::shared_ptr<LoggingProxy> logger;

public:

    GameFacade(GameField& field, std::shared_ptr<IObservable> bus, std::shared_ptr<Base> b);
    ~GameFacade();

    void executeCommand(std::shared_ptr<Command> cmd) {
        if (logger) {
            logger->log(LogEvent(LogLevel::INFO_LEVEL, "USER", "Menu command executed"));
        }
        history.push(cmd);
        cmd->execute();
    }

    void processInput(const std::string& input);
    void placeTerrain(int terrainChoice, int x, int y);
    void placeObject(int objectChoice, int x, int y);
    void printUnits();

    void saveGame(const std::string& filename);
    void loadGame(const std::string& filename);

    void createUnit(int type, int x, int y) { mediator->createUnit(type, x, y); }
    void moveUnit(int id, int x, int y) { mediator->moveUnit(id, x, y); }
    void attack(int a, int t) { mediator->resolveCombat(a, t); }
    void collectResource(int u, int r) { mediator->collectResource(u, r); }
    void heal(int m, int t) { mediator->healUnit(m, t); }
    void buildBuilding(const std::string& t, int x, int y) { mediator->buildBuilding(t, x, y); }
    void research(const std::string& t) { mediator->startResearch(t); }
    void distributeResources(const std::string& f, const std::string& t, int a) { mediator->distributeResources(f, t, a); }
    void produceUnit(int bid, const std::string& ut) { mediator->produceUnit(bid, ut); }
    void getStats(const std::string& s = "") { mediator->getStats(s); }
    void interact(int id, int x, int y) { mediator->interactWithObject(id, x, y); }

    std::shared_ptr<GameMediator> getMediator() { return mediator; }
    std::shared_ptr<LoggingProxy> getLogger() { return logger; }
};