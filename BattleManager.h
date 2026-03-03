// ========================================
// BATTLE MANAGER CLASS - Combat System Controller
// ========================================
// Orchestrates all combat between Player and Enemy. Manages turn order,
// damage calculation, attack execution, and passive effect application.
// Core battle logic including damage formula and player/enemy turn logic.
//
// Role in Game Architecture:
// - Central to Use Case 3: Battle an Enemy
// - Manages combat flow and mechanics
// - Applies passive effects during damage calculation
// - Created by GameManager for each battle
// ========================================

#ifndef BATTLE_MANAGER_H
#define BATTLE_MANAGER_H

#include "Player.h"
#include "Enemy.h"
#include "Menu.h"
#include <algorithm>
#include <iostream>

using namespace std;

class BattleManager {
private:
    // ========== BATTLE STATE ==========
    Player& player;
    Enemy& enemy;
    Menu& menu;
    bool playerTurnFirst;        // Determined by speed comparison
    int heroShieldUses;          // Track remaining uses of Hero's Shield
    int currentFloor;            // Current floor (needed for Hero's Shield calculation)

    // ========== COMBAT CALCULATIONS ==========
    int calculateDamage(Character& attacker, Character& defender, const Attack& atk);
    bool hasPassive(int passiveId);
    void applyPassiveEffects(int& damage, const Attack& atk, bool isPlayerDefending);

public:
    // ========== CONSTRUCTOR ==========
    BattleManager(Player& p, Enemy& e, Menu& m, int floor);

    // ========== BATTLE FLOW ==========
    void startBattle();        // Main battle loop
    void playerTurn();         // Handle player's turn
    void enemyTurn();          // Handle enemy's turn
};

#endif