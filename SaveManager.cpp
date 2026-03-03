#include "SaveManager.h"
#include <fstream>
#include <iostream>
#include <sstream>

using namespace std;

void SaveManager::saveGame(const Player& p, int floor) {
    ofstream file("savegame.txt");
    if (!file.is_open()) {
        cout << "Error: Could not create save file!\n";
        return;
    }

    file << p.getName() << "\n";
    file << p.getHP() << " " << p.getMaxHP() << "\n";
    file << p.getAtk() << " " << p.getDef() << " " << p.getMag() << " " << p.getMDef() << " " << p.getSpd() << "\n";
    file << p.getGold() << "\n";
    file << floor << "\n";

    // Save inventory
    const auto& inv = p.getInventory();
    file << inv.size() << "\n";
    for (int id : inv) {
        file << id << " ";
    }
    file << "\n";

    // Save passives
    const auto& passives = p.getPassives();
    file << passives.size() << "\n";
    for (int id : passives) {
        file << id << " ";
    }
    file << "\n";

    // Save attack IDs
    const auto& attackIds = p.getAttackIds();
    file << attackIds.size() << "\n";
    for (int id : attackIds) {
        file << id << " ";
    }
    file << "\n";

    file.close();
    cout << "Game saved successfully!\n";
}

bool SaveManager::loadGame(Player& p, int& floor, vector<int>& attackIds) {
    ifstream file("savegame.txt");
    if (!file.is_open()) {
        cout << "Error: Save file not found!\n";
        return false;
    }

    string name;
    int hp, maxHp, atk, def, mag, mdef, spd, gold;

    getline(file, name);
    file >> hp >> maxHp >> atk >> def >> mag >> mdef >> spd >> gold >> floor;

    // Apply ALL loaded stats to the player
    p.setHP(hp);
    p.setMaxHP(maxHp);
    p.setAtk(atk);
    p.setDef(def);
    p.setMag(mag);
    p.setMDef(mdef);
    p.setSpd(spd);
    p.setGold(gold);

    // Load inventory
    int invSize;
    file >> invSize;
    for (int i = 0; i < invSize; i++) {
        int id;
        file >> id;
        p.addTreasure(id);
    }

    // Load passives
    int passiveSize;
    file >> passiveSize;
    for (int i = 0; i < passiveSize; i++) {
        int id;
        file >> id;
        p.addPassive(id);
    }

    // Load attack IDs
    int attackSize;
    file >> attackSize;
    attackIds.clear();
    for (int i = 0; i < attackSize; i++) {
        int id;
        file >> id;
        attackIds.push_back(id);
    }

    file.close();
    cout << "Game loaded successfully!\n";
    cout << "Welcome back, " << p.getName() << "!\n";
    cout << "Stats - HP: " << p.getHP() << "/" << p.getMaxHP() << ", Gold: " << p.getGold() << "\n";

    return true;
}

bool SaveManager::saveFileExists() {
    ifstream file("savegame.txt");
    return file.good();
}