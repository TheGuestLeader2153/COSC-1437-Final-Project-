// ========================================
// PASSIVE CLASS - Passive Ability Data Structure
// ========================================
// Represents passive abilities that grant special effects to the player.
// Each passive has an ID, name, and description. Passives are acquired
// through treasures and battles, then applied during combat.
//
// Passive Types (IDs):
// - ID 1: Thick Skin (reduce physical damage by 30%)
// - ID 2: Magic Shield (reduce magic damage by 30%)
// - ID 3: Swift (increase speed by 2)
// - ID 4: Hero's Shield (nullify damage, uses = floor/4)
//
// Role in Game Architecture:
// - Part of Treasure/Reward System (Use Case 4)
// - Applied during battles (Use Case 3)
// ========================================

#ifndef PASSIVE_H
#define PASSIVE_H

#include <string>

using namespace std;

class Passive {
private:
    // ========== PASSIVE PROPERTIES ==========
    int id;              // Unique passive ID (used for effect application)
    string name;         // Passive name
    string description;  // Description of passive effect

public:
    // ========== CONSTRUCTOR ==========
    Passive(int pid = 0, string n = "", string desc = "");

    // ========== GETTERS ==========
    int getId() const;
    string getName() const;
    string getDescription() const;
};

#endif