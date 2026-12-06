#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include "GameFacade.h"
#include "Building.h"
#include "GameSaver.h"
#include "GameLoader.h"
#include "FileValidator.h"
#include <iostream>
#include <stdexcept>
#include "GameData.h"
#include "Commands.h"

GameFacade::GameFacade(GameField& field, std::shared_ptr<IObservable> bus, std::shared_ptr<Base> b)
    : base(b) {
    if (!b) throw std::invalid_argument("Base cannot be null");

    logger = std::make_shared<LoggingProxy>();
    mediator = std::make_shared<GameMediator>(field, bus, *b);
    mediator->setLogger(logger);
    bus->subscribe(b.get());

    auto createH = std::make_shared<CreateHandler>(*mediator);
    auto moveH = std::make_shared<MoveHandler>(*mediator);
    auto atkH = std::make_shared<AttackHandler>(*mediator);
    auto collectH = std::make_shared<CollectHandler>(*mediator);
    auto healH = std::make_shared<HealHandler>(*mediator);
    auto buildH = std::make_shared<BuildHandler>(*mediator);
    auto researchH = std::make_shared<ResearchHandler>(*mediator);
    auto produceH = std::make_shared<ProduceHandler>(*mediator);
    auto distributeH = std::make_shared<DistributeHandler>(*mediator);
    auto statsH = std::make_shared<StatsHandler>(*mediator);
    auto setLoggerH = std::make_shared<SetLoggerHandler>(*logger);
    auto setFormatH = std::make_shared<SetFormatHandler>(*logger);

    auto saveH = std::make_shared<SaveHandler>(*this);
    auto loadH = std::make_shared<LoadHandler>(*this);

    createH->setNext(moveH);
    moveH->setNext(atkH);
    atkH->setNext(collectH);
    collectH->setNext(healH);
    healH->setNext(buildH);
    buildH->setNext(researchH);
    researchH->setNext(produceH);
    produceH->setNext(distributeH);
    distributeH->setNext(statsH);
    statsH->setNext(setLoggerH);
    setLoggerH->setNext(setFormatH);
    setFormatH->setNext(saveH);
    saveH->setNext(loadH);
    chain = createH;
}
GameFacade::~GameFacade() = default;

void GameFacade::processInput(const std::string& input) {
    logger->log(LogEvent(LogLevel::INFO_LEVEL, "USER", input));
    if (!chain->handle(input, history)) {
        std::cout << "[Фасад] Неизвестная команда: " << input << "\n";
        logger->log(LogEvent(LogLevel::WARNING_LEVEL, "USER", "Unknown command: " + input));
    }
}


void GameFacade::saveGame(const std::string& filename) {
    try {
        GameMemento memento;
        memento.unitsData = mediator->getUnitManager().getUnitsData();
        memento.baseData = base->getBaseData();
        GameField& field = mediator->getField();
        memento.mapData.width = field.getWidth();
        memento.mapData.height = field.getHeight();

        if (GameSaver::save(memento, filename)) {
            logger->log(LogEvent(LogLevel::INFO_LEVEL, "SAVE", "Game saved to " + filename));
            std::cout << "[Сохранение] Игра сохранена в " << filename << "\n";
        }
        else {
            logger->log(LogEvent(LogLevel::ERROR_LEVEL, "SAVE", "Failed to save game to " + filename));
        }
    }
    catch (const std::exception& e) {
        logger->log(LogEvent(LogLevel::ERROR_LEVEL, "SAVE", "Exception: " + std::string(e.what())));
        std::cout << "[Ошибка сохранения] " << e.what() << "\n";
    }
}

void GameFacade::loadGame(const std::string& filename) {
    try {
        GameMemento memento = GameLoader::load(filename);

        mediator->getUnitManager().restoreUnitsData(memento.unitsData);
        base->restoreBaseData(memento.baseData);

        logger->log(LogEvent(LogLevel::INFO_LEVEL, "LOAD", "Game loaded from " + filename));
        std::cout << "[Загрузка] Игра загружена из " << filename << "\n";
    }
    catch (const std::exception& e) {
        logger->log(LogEvent(LogLevel::ERROR_LEVEL, "LOAD", "Exception: " + std::string(e.what())));
        std::cout << "[Ошибка загрузки] " << e.what() << "\n";
    }
}

void GameFacade::placeTerrain(int terrainChoice, int x, int y) {
    std::shared_ptr<Terrain> t;
    switch (terrainChoice) {
    case 1: t = std::make_shared<Plains>(); break;
    case 2: t = std::make_shared<Forest>(); break;
    case 3: t = std::make_shared<Swamp>(); break;
    case 4: t = std::make_shared<Mountains>(); break;
    default:
        logger->log(LogEvent(LogLevel::ERROR_LEVEL, "USER", "Invalid terrain choice: " + std::to_string(terrainChoice)));
        return;
    }
    logger->log(LogEvent(LogLevel::INFO_LEVEL, "USER", "sets terrain to " + std::to_string(terrainChoice) + " at (" + std::to_string(x) + "," + std::to_string(y) + ")"));
    mediator->setTerrain(x, y, t);
}

void GameFacade::placeObject(int objectChoice, int x, int y) {
    std::shared_ptr<NeutralObject> o;
    switch (objectChoice) {
    case 1: o = std::make_shared<TreasureChest>(); break;
    case 2: o = std::make_shared<Trap>(); break;
    case 3: o = std::make_shared<Altar>(); break;
    default:
        logger->log(LogEvent(LogLevel::ERROR_LEVEL, "USER", "Invalid object choice: " + std::to_string(objectChoice)));
        return;
    }
    logger->log(LogEvent(LogLevel::INFO_LEVEL, "USER", "places object " + std::to_string(objectChoice) + " at (" + std::to_string(x) + "," + std::to_string(y) + ")"));
    mediator->setObject(x, y, o);
}

void GameFacade::printUnits() {
    logger->log(LogEvent(LogLevel::INFO_LEVEL, "USER", "Requested unit list"));
    std::cout << "Юниты (" << base->getUnitCount() << "):\n";
    for (const auto& u : base->getUnits()) {
        std::cout << "  ID: " << u->getId() << " | " << u->getName()
            << " | HP: " << u->getHealth() << " | (" << u->getX() << "," << u->getY() << ")\n";
    }
}
void SaveCommand::execute() {
    facade.saveGame(filename);
}

void LoadCommand::execute() {
    facade.loadGame(filename);
}