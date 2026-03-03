#include "FloorManager.h"

FloorManager::FloorManager(int num, string cat, Enemy* en, int goal, bool boss, vector<Treasure> ts)
    : floorNumber(num), category(cat), enemy(en), goldGoal(goal), isBossFloor(boss), treasures(ts) {
}

FloorManager::~FloorManager() {
    if (enemy != nullptr) {
        delete enemy;
    }
}

int FloorManager::getFloorNumber() const {
    return floorNumber;
}

string FloorManager::getCategory() const {
    return category;
}

Enemy* FloorManager::getEnemy() const {
    return enemy;
}

int FloorManager::getGoldGoal() const {
    return goldGoal;
}

bool FloorManager::getIsBossFloor() const {
    return isBossFloor;
}

const vector<Treasure>& FloorManager::getTreasures() const {
    return treasures;
}

bool FloorManager::isBeastFloor() const {
    return category == "Beast";
}

bool FloorManager::isLowerDemonFloor() const {
    return category == "LowerDemon";
}

bool FloorManager::isUndeadFloor() const {
    return category == "Undead";
}

bool FloorManager::isHighDemonFloor() const {
    return category == "HigherDemon";
}