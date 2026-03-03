// ========================================
// GAME MANAGER CLASS - Main Game Control & Progression
// ========================================
// Central controller for overall game flow, floor progression, enemy
// spawning, treasure distribution, and stat rewards. Manages master lists
// of all game data (treasures, passives, attacks) and coordinates all
// major systems.
//
// Role in Game Architecture:
// - Main control hub for game progression (Use Cases 1, 2, 3, 4, 5)
// - Owns Player and Menu objects
// - Manages master lists of all treasures, passives, and attacks
// - Spawns enemies for each floor
// - Handles save/load through SaveManager
// ========================================

#ifndef GAME_MANAGER_H
#define GAME_MANAGER_H

#include "Player.h"
#include "Enemy.h"
#include "Menu.h"
#include "SaveManager.h"
#include "Treasure.h"
#include "Passive.h"
#include "Attack.h"
#include "FloorManager.h"
#include "Cerberus.h"
#include "Avarus.h"
#include "Metus.h"
#include "Pompey.h"
#include <vector>

using namespace std;

class GameManager {
private:
    // ========== GAME STATE ==========
    Player player;
    Menu menu;
    int currentFloor;
    int goldGoal;              // Gold required to proceed to next floor
    bool bossFightWon;         // Track if current floor's boss has been defeated

    // ========== MASTER DATA LISTS ==========
    vector<Treasure> allTreasures;  // All treasures in game (indexed by ID)
    vector<Passive> allPassives;    // All passives in game (indexed by ID)
    vector<Attack> allAttacks;      // All attacks in game (indexed by ID)
    SaveManager saveManager;        // Handles save/load operations

    // ========== PRIVATE HELPER METHODS ==========
    void initializeMasterLists();        // Load all treasures, passives, attacks
    Enemy* spawnEnemyForFloor(int floor);// Create enemy for given floor
    void setGoldGoal(int floor);         // Set gold goal or mark as boss floor
    void gameLoop();                     // Main exploration/battle loop
    void autoSaveGame();                 // Save after floor completion
    void tryGiveAttackReward();          // Check for attack rewards based on floor

public:
    // ========== CONSTRUCTOR & PUBLIC METHODS ==========
    GameManager(const string& playerName);
    void startGame();                    // Begin new game
    void progressFloor();                // Move to next floor
    void loadAndResume(const Player& loadedPlayer, int loadedFloor); // Resume saved game
    const vector<Attack>& getAllAttacks() const { return allAttacks; }
    int getFreeStatPointsForFloor(int floor) const;
};

#endif