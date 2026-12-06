#pragma once
#include "GameData.h"
#include "FileValidator.h"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <string>

class GameLoader {
public:
    static GameMemento load(const std::string& filename) {
        if (!FileValidator::validate(filename)) {
            throw std::runtime_error("Ошибка валидации файла сохранения");
        }

        std::ifstream file(filename, std::ios::binary);
        if (!file.is_open()) {
            throw std::runtime_error("Не удалось открыть файл для загрузки");
        }

        GameMemento memento;
        std::string signature, versionStr, checksumStr;

        std::getline(file, signature);
        std::getline(file, versionStr);
        std::getline(file, checksumStr);
        if (!checksumStr.empty() && checksumStr.back() == '\r') checksumStr.pop_back();

        size_t unitCount;
        file >> unitCount;
        for (size_t i = 0; i < unitCount; ++i) {
            UnitData u;
            file >> u.id >> u.type >> u.health >> u.attack >> u.armor >> u.x >> u.y;

            std::string dummy;
            std::getline(file, dummy);
            std::getline(file, u.currentOrder);

            memento.unitsData.push_back(u);
        }

        file >> memento.baseData.wood >> memento.baseData.metal >> memento.baseData.energy;
        size_t buildingCount;
        file >> buildingCount;
        for (size_t i = 0; i < buildingCount; ++i) {
            BuildingData b;
            file >> b.type >> b.x >> b.y >> b.progress;
            memento.baseData.buildings.push_back(b);
        }

        std::string dummy;
        std::getline(file, dummy);
        std::getline(file, memento.baseData.researchName);
        file >> memento.baseData.researchRemaining;

        file >> memento.mapData.width >> memento.mapData.height;
        memento.mapData.terrainTypes.resize(memento.mapData.height, std::vector<int>(memento.mapData.width));
        for (int y = 0; y < memento.mapData.height; ++y) {
            for (int x = 0; x < memento.mapData.width; ++x) {
                file >> memento.mapData.terrainTypes[y][x];
            }
        }

        size_t objectCount;
        file >> objectCount;
        for (size_t i = 0; i < objectCount; ++i) {
            NeutralObjectData o;
            file >> o.type >> o.x >> o.y >> o.isUsed;
            memento.neutralObjectsData.push_back(o);
        }
        file >> memento.progressData.turnNumber;

        if (file.fail()) {
            throw std::runtime_error("Ошибка чтения данных из файла");
        }

        std::cout << "[Загрузка] Состояние успешно восстановлено из " << filename << "\n";
        return memento;
    }
};