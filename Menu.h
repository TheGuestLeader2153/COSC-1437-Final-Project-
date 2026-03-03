// ========================================
// MENU CLASS - User Interface Display System
// ========================================
// Handles all menu displays and prompts to the player. Provides UI for:
// - Main menu (start, load, instructions, exit)
// - Status screens (player, enemy, treasures, passives, attacks)
// - Exploration menu (floor navigation)
// - General message display
//
// Role in Game Architecture:
// - Central to all Use Cases (UI presentation layer)
// - Integrated with all major systems
// - Referenced by GameManager, BattleManager, and game loop
// ========================================

#ifndef MENU_H
#define MENU_H

#include "Character.h"
#include "Player.h"
#include "Treasure.h"
#include <string>
#include <vector>

using namespace std;

class Menu {
public:
    // ========== MAIN MENU ==========
    void showMainMenu();
    
    // ========== STATUS DISPLAYS ==========
    void showStatusMenu(const Character& c);
    void showAttackMenu(const Character& c);
    void showInventoryMenu(const Player& p, const vector<Treasure>& treasures);
    
    // ========== EXPLORATION & GENERAL ==========
    void showExplorationMenu(int floor, int gold, int goldGoal);
    void displayMessage(const string& msg);
};

#endif