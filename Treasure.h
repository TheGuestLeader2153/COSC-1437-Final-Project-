// ========================================
// TREASURE CLASS - Collectible Item Data Structure
// ========================================
// Represents treasure items found throughout the tower. Treasures provide
// gold value and can grant passive abilities or stat boosts to the player.
// Players collect treasures from enemies, random finds, or floor rewards.
//
// Role in Game Architecture:
// - Part of Reward System (Use Cases 3, 4)
// - Manages player progression through stat boosts and passives
// - Stored in player inventory with IDs for save/load
// ========================================

#ifndef TREASURE_H
#define TREASURE_H

#include <string>

using namespace std;

class Treasure {
private:
    // ========== TREASURE PROPERTIES ==========
    string name;         // Treasure name
    int goldValue;       // Gold worth when added to inventory
    string description;  // Description of treasure
    int id;              // Unique ID (used for save/load and lookup)

public:
    // ========== CONSTRUCTOR ==========
    Treasure(const string& n = "", int value = 0, const string& desc = "", int tid = 0);

    // ========== GETTERS ==========
    int getId() const;
    int getGoldValue() const;
    string getName() const;
    string getDescription() const;
};

#endif