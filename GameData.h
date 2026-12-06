#pragma once
#include <string>
#include <vector>

struct UnitData {
    int id;
    int type;
    int health;
    int attack;
    int armor;
    int x, y;
    std::string currentOrder;
};

struct BuildingData {
    std::string type;
    int x, y;
    int progress;
};

struct BaseData {
    int wood = 0;
    int metal = 0;
    int energy = 0;
    int health = 1000;
    int maxUnits = 10;
    int currentUnits = 0;
    std::vector<BuildingData> buildings;
    std::string researchName;
    int researchRemaining = 0;
};

struct MapData {
    int width;
    int height;
    std::vector<std::vector<int>> terrainTypes;
};

struct NeutralObjectData {
    std::string type;
    int x, y;
    bool isUsed;
};

struct GameProgressData {
    int turnNumber;
};

struct GameMemento {
    int version = 1;
    unsigned int checksum = 0;
    std::vector<UnitData> unitsData;
    BaseData baseData;
    MapData mapData;
    std::vector<NeutralObjectData> neutralObjectsData;
    GameProgressData progressData;
};