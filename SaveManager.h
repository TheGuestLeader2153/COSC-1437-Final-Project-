// ========================================
// SAVE MANAGER CLASS - Game State Persistence
// ========================================
// Handles saving and loading of game state to/from "savegame.txt".
// Persists player stats, inventory, passives, attacks, gold, and
// current floor number.
//
// Role in Game Architecture:
// - Central to Use Cases 2 (Load Game) and 5 (Save Game)
// - Automatic saves occur after floor completion
// - Manages single save file for game state
// ========================================

#ifndef SAVE_MANAGER_H
#define SAVE_MANAGER_H

#include "Player.h"
#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

class SaveManager {
public:
    // ========== SAVE/LOAD OPERATIONS ==========
    void saveGame(const Player& p, int floor);          // Save game state to file
    bool loadGame(Player& p, int& floor, vector<int>& attackIds); // Load game state from file
    bool saveFileExists();                              // Check if save file exists
};

#endif