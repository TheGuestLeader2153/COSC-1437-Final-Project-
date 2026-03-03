// ========================================
// ATTACK CLASS - Combat Move Data Structure
// ========================================
// Represents a combat attack/move that characters can use during battle.
// Each attack has a name, power, point usage (per-floor limit), and type.
// Attacks are stored in a master list managed by GameManager and used by
// both Player and Enemy combatants.
//
// Role in Game Architecture:
// - Part of Combat System (Use Case 3)
// - Integral to Character class (each has a vector of attacks)
// ========================================

#ifndef ATTACK_H
#define ATTACK_H

#include <string>

using namespace std;

class Attack {
private:
    // ========== ATTACK PROPERTIES ==========
    string name;       // Attack name
    int power;         // Power value (used in damage calculation)
    int points;        // Remaining uses this floor
    int maxPoints;     // Max uses per floor
    string type;       // "Physical" or "Magic" (determines stat used for damage)

public:
    // ========== CONSTRUCTOR ==========
    Attack(const string& n = "", int pw = 0, const string& t = "Physical", int pts = 10);

    // ========== GETTERS ==========
    string getName() const;
    int getPower() const;
    string getType() const;
    int getPoints() const;
    int getMaxPoints() const;

    // ========== ATTACK USAGE ==========
    bool canUse() const;       // Check if attack has uses remaining
    void useAttack();          // Consume one use of the attack
    void restorePoints();      // Restore uses to max (called at floor start)
};

#endif