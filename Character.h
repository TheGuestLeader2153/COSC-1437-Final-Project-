// ========================================
// CHARACTER CLASS - Base Class for All Combatants
// ========================================
// Stores essential combat stats and attack moves that are shared between
// Player and Enemy combatants. All characters have HP, attack, defense,
// magic, magical defense, and speed stats.
//
// Role in Game Architecture:
// - Base class for Player and Enemy (Inheritance hierarchy)
// - Central to Use Case 3: Battle an Enemy
// ========================================

#ifndef CHARACTER_H
#define CHARACTER_H

#include <string>
#include <vector>
#include "Attack.h"

using namespace std;

class Character {
protected:
    string name;
    int hp, maxHp;
    int atk, def;
    int mag, mdef;
    int spd;

public:
    // ========== MEMBER VARIABLES ==========
    vector<Attack> attacks; // Made public so derived classes can modify

    // ========== CONSTRUCTOR & DESTRUCTOR ==========
    Character(string n = "", int h = 5, int a = 5, int d = 5, int m = 5, int md = 5, int s = 5);
    virtual ~Character();

    // ========== GETTERS ==========
    string getName() const;
    int getHP() const;
    int getMaxHP() const;
    int getAtk() const;
    int getDef() const;
    int getMag() const;
    int getMDef() const;
    int getSpd() const;
    const vector<Attack>& getAttacks() const;

    // ========== COMBAT ACTIONS ==========
    void takeDamage(int dmg);
    bool isAlive() const;
    void addAttack(const Attack& atk);
    void heal(int amount);
    void increaseStat(const string& stat, int amount);
};

#endif