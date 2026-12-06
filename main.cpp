#define NOMINMAX
#include <iostream>
#include <limits>
#include <string>
#include <locale>
#include <windows.h>
#include "GameFacade.h"
#include "Building.h"
#include <fstream>

#ifdef max
#undef max
#endif

int main() {
    SetConsoleCP(1251);
    SetConsoleOutputCP(1251);
    setlocale(LC_ALL, "Russian");

    auto eventBus = std::make_shared<IObservable>();
    auto base = std::make_shared<Base>(1);
    GameField field(10, 10);
    GameFacade game(field, eventBus, base);

    int choice;
    while (true) {
        std::cout << "\nМеню\n"
            << "1. Создать юнита\n"
            << "2. Переместить\n"
            << "3. Атаковать\n"
            << "4. Собрать ресурс\n"
            << "5. Лечить\n"
            << "6. Построить здание\n"
            << "7. Исследовать\n"
            << "8. Распределить ресурсы\n"
            << "9. Произвести в здании\n"
            << "10. Показать карту\n"
            << "11. Показать юнитов\n"
            << "12. Показать статистику\n"
            << "13. Установить ландшафт\n"
            << "14. Установить объект\n"
            << "15. Взаимодействовать с объектом\n"
            << "16. Ввести текстовую команду\n"
            << "17. Управление логированием (set_logger/set_format)\n"
            << "18. Сохранить игру\n"
            << "19. Загрузить игру\n"
            << "20. Демонстрационные сценарии (5-я лаба)\n"
            << "0. Выход\n"
            << "Выбор: ";
        if (!(std::cin >> choice)) break;
        std::cin.ignore((std::numeric_limits<std::streamsize>::max)(), '\n');
        if (choice == 0) break;

        int x, y, id, targetId, typeChoice, terrainChoice, objectChoice, amount, buildingId;
        std::string s1, s2;
        switch (choice) {
        case 1:
            std::cout << "Тип (1-Пех, 2-Луч, 3-Кав, 4-Раб, 5-Разв, 6-Танк, 7-Мед): "; std::cin >> typeChoice;
            std::cout << "X: "; std::cin >> x;
            std::cout << "Y: "; std::cin >> y;
            game.executeCommand(std::make_shared<CreateUnitCommand>(*game.getMediator(), typeChoice, x, y));
            break;

        case 2:
            std::cout << "ID: "; std::cin >> id;
            std::cout << "X: "; std::cin >> x;
            std::cout << "Y: "; std::cin >> y;
            game.executeCommand(std::make_shared<MoveUnitCommand>(*game.getMediator(), id, x, y));
            break;

        case 3:
            std::cout << "ID атакующего: "; std::cin >> id;
            std::cout << "ID цели: "; std::cin >> targetId;
            game.executeCommand(std::make_shared<AttackCommand>(*game.getMediator(), id, targetId));
            break;

        case 4:
            std::cout << "ID Рабочего: "; std::cin >> id;
            game.executeCommand(std::make_shared<CollectResourceCommand>(*game.getMediator(), id, 1));
            break;

        case 5:
            std::cout << "ID Медика: "; std::cin >> id;
            std::cout << "ID цели: "; std::cin >> targetId;
            game.executeCommand(std::make_shared<HealCommand>(*game.getMediator(), id, targetId));
            break;

        case 6: {
            std::cout << "1. Барак\n2. Лаборатория\n3. Склад\n4. Электростанция\n5. Госпиталь\nВаш выбор: ";
            std::cin >> typeChoice;
            std::string bType;
            if (typeChoice == 1) bType = "barracks";
            else if (typeChoice == 2) bType = "lab";
            else if (typeChoice == 3) bType = "warehouse";
            else if (typeChoice == 4) bType = "powerplant";
            else if (typeChoice == 5) bType = "hospital";
            else { std::cout << "Неверно.\n"; break; }
            std::cout << "X: "; std::cin >> x;
            std::cout << "Y: "; std::cin >> y;
            game.executeCommand(std::make_shared<BuildBuildingCommand>(*game.getMediator(), bType, x, y));
            break;
        }

        case 7:
            std::cout << "Технология: "; std::cin >> s1;
            game.executeCommand(std::make_shared<ResearchCommand>(*game.getMediator(), s1));
            break;

        case 8: {
            std::cout << "1. Дерево\n2. Металл\n3. Энергия\nОткуда: ";
            std::cin >> typeChoice;
            if (typeChoice == 1) s1 = "wood";
            else if (typeChoice == 2) s1 = "metal";
            else if (typeChoice == 3) s1 = "energy";
            else { std::cout << "Неверно.\n"; break; }

            std::cout << "1. Барак\n2. Лаборатория\n3. Склад\nКуда: ";
            std::cin >> objectChoice;
            if (objectChoice == 1) s2 = "barracks";
            else if (objectChoice == 2) s2 = "lab";
            else if (objectChoice == 3) s2 = "warehouse";
            else { std::cout << "Неверно\n"; break; }

            std::cout << "Сколько: "; std::cin >> amount;

            game.executeCommand(std::make_shared<DistributeResourcesCommand>(*game.getMediator(), s1, s2, amount));
            break;
        }

        case 9: {
            std::cout << "ID здания: "; std::cin >> buildingId;
            std::cout << "1. Пехотинец\n2. Лучник\n3. Кавалерия\n4. Рабочий\n5. Разведчик\n6. Танк\n7. Медик\nТип юнита: ";
            std::cin >> typeChoice;
            std::string ut;
            if (typeChoice == 1) ut = "infantry";
            else if (typeChoice == 2) ut = "archer";
            else if (typeChoice == 3) ut = "cavalry";
            else if (typeChoice == 4) ut = "worker";
            else if (typeChoice == 5) ut = "scout";
            else if (typeChoice == 6) ut = "tank";
            else if (typeChoice == 7) ut = "medic";
            else { std::cout << "Неверно.\n"; break; }

            game.executeCommand(std::make_shared<ProduceUnitCommand>(*game.getMediator(), buildingId, ut));
            break;
        }
        case 10:
            field.printMap(); break;
        case 11:
            game.printUnits(); break;
        case 12: {
            std::cout << "1. Всё\n2. Юниты\n3. Здания\n4. Ресурсы\nВыбор: ";
            std::cin >> typeChoice;
            std::string sub = "all";
            if (typeChoice == 2) sub = "units";
            else if (typeChoice == 3) sub = "buildings";
            else if (typeChoice == 4) sub = "resources";
            else if (typeChoice != 1) { std::cout << "Неверно.\n"; break; }
            game.executeCommand(std::make_shared<StatsCommand>(*game.getMediator(), sub));
            break;
        }
        case 13: {
            std::cout << "Выберите тип ландшафта:\n"
                << "1. Равнина\n"
                << "2. Лес\n"
                << "3. Болото\n"
                << "4. Горы\n"
                << "Ваш выбор: ";
            std::cin >> terrainChoice;
            if (terrainChoice < 1 || terrainChoice > 4) {
                std::cout << "Неверный тип ландшафта.\n";
                break;
            }

            std::cout << "X: "; std::cin >> x;
            std::cout << "Y: "; std::cin >> y;

            game.placeTerrain(terrainChoice, x, y);
            break;
        }
        case 14: {
            std::cout << "Выберите нейтральный объект:\n"
                << "1. Сундук\n"
                << "2. Ловушка\n"
                << "3. Алтарь\n"
                << "Ваш выбор: ";
            std::cin >> objectChoice;

            if (objectChoice < 1 || objectChoice > 3) {
                std::cout << "Неверный выбор объекта\n";
                break;
            }

            std::cout << "X: "; std::cin >> x;
            std::cout << "Y: "; std::cin >> y;

            game.placeObject(objectChoice, x, y);
            break;
        }
        case 15:
            std::cout << "ID юнита: "; std::cin >> id;
            std::cout << "X: "; std::cin >> x;
            std::cout << "Y: "; std::cin >> y;
            game.interact(id, x, y); break;
        case 16: {
            std::cout << "Команда: ";
            std::string line;
            std::getline(std::cin, line);
            if (!line.empty()) game.processInput(line);
            break;
        }
        case 17: {
            std::cout << "Введите команду (например, set_logger console, set_format json, set_logger null): ";
            std::string line;
            std::getline(std::cin, line);
            if (!line.empty()) game.processInput(line);
            break;
        }
        case 18:
            std::cout << "Имя файла для сохранения: "; std::cin >> s1;
            game.saveGame(s1);
            break;
        case 19:
            std::cout << "Имя файла для загрузки: "; std::cin >> s1;
            game.loadGame(s1);
            break;
        case 20: {
            std::cout << "\nСценарий 1: Сохранение текущего состояния\n";
            game.processInput("create unit infantry at 5,5");
            game.processInput("move unit 1 to 10,10");
            game.processInput("save game1.sav");

            std::cout << "\nСценарий 2: Загрузка сохраненного состояния\n";
            game.processInput("move unit 1 to 2,2");
            game.processInput("stats units");
            game.processInput("load game1.sav");
            game.processInput("stats units");

            std::cout << "\nСценарий 3: Загрузка поврежденного файла\n";
            {
                std::ifstream inFile("game1.sav", std::ios::binary);
                std::string content((std::istreambuf_iterator<char>(inFile)), std::istreambuf_iterator<char>());
                inFile.close();

                if (!content.empty()) {
                    content[content.size() - 1] = 'X';
                }

                std::ofstream outFile("bad_save.sav", std::ios::binary);
                outFile << content;
            }
            game.processInput("load bad_save.sav");

            std::cout << "\nСценарий 4: Сохранение и продолжение без перезапуска\n";
            game.processInput("create unit archer at 1,1");
            game.processInput("create unit archer at 2,2");
            game.processInput("save mid.sav");
            game.processInput("attack unit 2 target 3");
            game.processInput("load mid.sav");
            game.processInput("stats units");
            break;
        }
        default:
            std::cout << "Неверный ввод\n";
            break;
        }
    }
    return 0;
}
