#pragma once
#include "GameData.h"
#include "FileValidator.h"
#include <fstream>
#include <sstream>
#include <iostream>

class GameSaver {
public:
    static bool save(const GameMemento& memento, const std::string& filename) {
        std::ofstream file(filename, std::ios::binary);
        if (!file.is_open()) return false;

        std::stringstream body;
        body << memento.unitsData.size() << "\n";
        for (const auto& u : memento.unitsData) {
            body << u.id << " " << u.type << " " << u.health << " " << u.attack << " " << u.armor
                << " " << u.x << " " << u.y << "\n";
            body << u.currentOrder << "\n";
        }

        body << memento.baseData.wood << " " << memento.baseData.metal << " " << memento.baseData.energy << "\n";
        body << memento.baseData.buildings.size() << "\n";
        for (const auto& b : memento.baseData.buildings) {
            body << b.type << " " << b.x << " " << b.y << " " << b.progress << "\n";
        }

        body << memento.baseData.researchName << "\n";
        body << memento.baseData.researchRemaining << "\n";

        body << memento.mapData.width << " " << memento.mapData.height << "\n";
        for (const auto& row : memento.mapData.terrainTypes) {
            for (int t : row) body << t << " ";
            body << "\n";
        }

        body << memento.neutralObjectsData.size() << "\n";
        for (const auto& o : memento.neutralObjectsData) {
            body << o.type << " " << o.x << " " << o.y << " " << o.isUsed << "\n";
        }

        std::string bodyStr = body.str();
        unsigned int checksum = FileValidator::calculateChecksum(bodyStr);

        file << "GAME_SAVE_V1\n";
        file << "1\n";
        file << checksum << "\n";
        file << bodyStr;

        if (!file.good()) {
            std::cout << "[Ошибка] Не удалось записать данные в файл\n";
            return false;
        }
        std::cout << "[Сохранение] Игра сохранена в " << filename << "\n";
        return true;
    }
};