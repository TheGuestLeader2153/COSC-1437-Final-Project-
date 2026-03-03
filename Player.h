// ========================================
// PLAYER CLASS - Derived from Character
// ========================================
// Extends Character with player-specific features: inventory (treasures),
// gold tracking, passive abilities, and stat point allocation.
// Represents the player ascending the tower.
//
// Role in Game Architecture:
// - Derived class of Character
// - Central to Use Cases 1, 2, 4, 5, 6, 7
// - Manages player progression (treasures, passives, stats)
// ========================================

#ifndef PLAYER_H
#define PLAYER_H

#include "Character.h"
#include <vector>

using namespace std;

class Player : public Character {
private:
    // ========== PLAYER INVENTORY & PROGRESSION ==========
    vector<int> inventory; // Store treasure IDs
    int gold;
    vector<int> passives; // Store passive IDs
    vector<int> attackIds; // Store attack IDs

public:
    // ========== CONSTRUCTOR ==========
    Player(const string& pName = "Hero");

    // ========== TREASURE MANAGEMENT ==========
    void addTreasure(int tid);
    int getGold() const;
    void addGold(int amount);
    void setGold(int amount);

    // ========== PASSIVE ABILITY MANAGEMENT ==========
    void addPassive(int passiveId);
    const vector<int>& getPassives() const;
    const vector<int>& getInventory() const;

    // ========== ATTACK MANAGEMENT ==========
    void addAttackById(int attackId);
    const vector<int>& getAttackIds() const;
    void loadAttacksFromIds(const vector<int>& ids, const vector<Attack>& masterList);

    // ========== SAVE/LOAD STATE SETTERS ==========
    void setHP(int h);
    void setMaxHP(int mh);
    void setAtk(int a);
    void setDef(int d);
    void setMag(int m);
    void setMDef(int md);
    void setSpd(int s);

    // ========== STAT POINT ALLOCATION ==========
    void allocateStatPoints(int points);
};

#endif