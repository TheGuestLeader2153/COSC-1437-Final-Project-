// ========================================
// CHARACTER IMPLEMENTATION
// Base class implementation for all character stats and combat actions
// ========================================

#include "Character.h"
#include <algorithm>

// ========== CONSTRUCTOR & DESTRUCTOR ==========
Character::Character(string n, int h, int a, int d, int m, int md, int s)
    : name(n), hp(h), maxHp(h), atk(a), def(d), mag(m), mdef(md), spd(s) {
}

Character::~Character() {}

// ========== GETTERS ==========
string Character::getName() const {
    return name;
}

int Character::getHP() const {
    return hp;
}

int Character::getMaxHP() const {
    return maxHp;
}

int Character::getAtk() const {
    return atk;
}

int Character::getDef() const {
    return def;
}

int Character::getMag() const {
    return mag;
}

int Character::getMDef() const {
    return mdef;
}

int Character::getSpd() const {
    return spd;
}

const vector<Attack>& Character::getAttacks() const {
    return attacks;
}

// ========== COMBAT ACTIONS ==========
void Character::takeDamage(int dmg) {
    hp -= dmg;
    if (hp < 0) hp = 0;
}

bool Character::isAlive() const {
    return hp > 0;
}

void Character::addAttack(const Attack& atk) {
    if (attacks.size() < 4) {
        attacks.push_back(atk);
    }
}

void Character::heal(int amount) {
    hp = min(hp + amount, maxHp);
}

void Character::increaseStat(const string& stat, int amount) {
    if (stat == "atk") atk += amount;
    else if (stat == "def") def += amount;
    else if (stat == "mag") mag += amount;
    else if (stat == "mdef") mdef += amount;
    else if (stat == "spd") spd += amount;
}