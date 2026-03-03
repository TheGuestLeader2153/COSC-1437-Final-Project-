// ========================================
// ENEMY CLASS - Derived from Character
// ========================================
// Extends Character with enemy-specific features: gold rewards, enemy
// categories (Beast, LowerDemon, Undead, HigherDemon), and boss status.
// Represents regular enemies and bosses that players encounter on each floor.
//
// Role in Game Architecture:
// - Derived class of Character
// - Central to Use Cases 1, 3 (Battle system)
// - Spawned by GameManager for each floor
// ========================================

#ifndef ENEMY_H
#define ENEMY_H

#include "Character.h"

using namespace std;

class Enemy : public Character {
private:
    // ========== ENEMY PROPERTIES ==========
    int goldReward;      // Gold awarded to player for defeating this enemy
    string category;     // Enemy type: "Beast", "LowerDemon", "Undead", "HigherDemon"
    bool isBoss;         // True if this is a floor's boss enemy

public:
    // ========== CONSTRUCTOR ==========
    Enemy(string n = "", int h = 10, int a = 4, int d = 2, int m = 2, int md = 2, int s = 3,
        int gold = 0, string cat = "Beast", bool boss = false);

    // ========== GETTERS ==========
    int getGoldReward() const;
    string getCategory() const;
    bool getIsBoss() const;

    // ========== COMBAT AI ==========
    int chooseAttackIndex() const;
};

#endif