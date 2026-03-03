// ========================================
// FLOOR MANAGER CLASS - Floor Data Container
// ========================================
// Encapsulates all data for a single tower floor: floor number, enemy
// category, the floor's specific enemy, gold goal, boss status, and
// available treasures. Provides category checking methods.
//
// Role in Game Architecture:
// - Data structure for individual floor properties
// - Used by GameManager during floor progression
// - Supports floor-specific rules and treasure distributions
// ========================================

#ifndef FLOOR_MANAGER_H
#define FLOOR_MANAGER_H

#include "Enemy.h"
#include "Treasure.h"
#include <vector>
#include <string>

using namespace std;

class FloorManager {
private:
    // ========== FLOOR PROPERTIES ==========
    int floorNumber;                  // Floor number (1-16)
    string category;                  // Category: "Beast", "LowerDemon", "Undead", "HigherDemon"
    Enemy* enemy;                     // Enemy on this floor
    int goldGoal;                     // Gold needed to progress (-1 if boss floor)
    bool isBossFloor;                 // True if this is a boss floor
    vector<Treasure> treasures;       // Treasures available on this floor

public:
    // ========== CONSTRUCTOR & DESTRUCTOR ==========
    FloorManager(int num, string cat, Enemy* en, int goal, bool boss, vector<Treasure> ts);
    ~FloorManager();

    // ========== GETTERS ==========
    int getFloorNumber() const;
    string getCategory() const;
    Enemy* getEnemy() const;
    int getGoldGoal() const;
    bool getIsBossFloor() const;
    const vector<Treasure>& getTreasures() const;

    // ========== CATEGORY CHECKERS ==========
    bool isBeastFloor() const;           // Floors 1-4
    bool isLowerDemonFloor() const;      // Floors 5-8
    bool isUndeadFloor() const;          // Floors 9-12
    bool isHighDemonFloor() const;       // Floors 13-16
};

#endif