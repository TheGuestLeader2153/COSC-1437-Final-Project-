#include "GameManager.h"
#include "BattleManager.h"
#include <iostream>
#include "InputUtils.h"

using namespace std;
#include <random>

mt19937& getRng() {
    static random_device rd;
    static mt19937 gen(rd());
    return gen;
}

double randomMultiplier(double min, double max) {
    static uniform_real_distribution<double> dist(min, max);
    return dist(getRng());
}


void GameManager::initializeMasterLists() {
    allTreasures.push_back(Treasure("Gold Lump", 10, "Worth 10 gold", 0));
    allTreasures.push_back(Treasure("Lost Ring", 25, "Worth 25 gold", 1));
    allTreasures.push_back(Treasure("Ruby Carbuncle", 50, "Worth 50 gold", 2));
    allTreasures.push_back(Treasure("Diamond", 100, "Worth 100 gold", 3));

    allPassives.push_back(Passive(1, "Thick Skin", "Reduces physical damage by 30%"));
    allPassives.push_back(Passive(2, "Magic Shield", "Reduces magic damage by 30%"));
    allPassives.push_back(Passive(3, "Swift", "Increases speed by 2"));
    allPassives.push_back(Passive(4, "Hero's shield", "Nullifies damage based on floor/4 uses"));

    // Master attack list - ID matches vector index
    allAttacks.push_back(Attack("Slash", 17, "Physical", 250));                // ID 0 - Starting attack
    allAttacks.push_back(Attack("Fireball", 24, "Magic", 200));               // ID 1 - Starting attack
    allAttacks.push_back(Attack("Vertical Slash", 33, "Physical", 150));      // ID 2 - Floor 2 reward
    allAttacks.push_back(Attack("Ultimate: Inferno Fire Blast", 100, "Magic", 3));      // ID 3 - Cerberus reward
    allAttacks.push_back(Attack("Heal", 0, "Magic", 8));                     // ID 4 - Floor 1 reward
    allAttacks.push_back(Attack("Reckless Charge", 67, "Physical", 50));      // ID 5 - Floor 3 reward
}

int GameManager::getFreeStatPointsForFloor(int floor) const {
    if (floor >= 1 && floor <= 4) return 10;
    if (floor >= 5 && floor <= 8) return 15;
    if (floor >= 9 && floor <= 12) return 20;
    if (floor >= 13 && floor <= 15) return 35;
    if (floor == 16) return 0;
    return 0;
}

Enemy* GameManager::spawnEnemyForFloor(int floor) {
    string category;
    string name;
    int hp, atk, def, mag, mdef, spd, gold;

    // Boss floors
    if (floor == 4) {
        return new Cerberus();
    }
    else if (floor == 8) {
        return new Avarus();
    }
    else if (floor == 12) {
        return new Metus();
    }
    else if (floor == 16) {
        return new Pompey();
    }

    // Regular enemies
    Enemy* enemy = nullptr;

    if (floor <= 4) {
        category = "Beast";
        vector<string> names = { "Horned Rabbit", "Ragin Boar", "Vile Hound" };
        name = names[floor - 1];
        hp = 15 + (floor * 5);
        atk = 5 + (floor * 1.5);
        mag = floor;
        def = 5 + floor;
        mdef = 5 + floor;
        spd = floor * 1.4;
        gold = static_cast<int>(hp * 1.5 * randomMultiplier(1.0, 2.0));
    }
    else if (floor <= 8) {
        category = "LowerDemon";
        vector<string> names = { "Goblin", "Imp", "Kobold" };
        name = names[floor - 5];
        hp = 25 + (floor * 6);
        atk = 7 + floor * 2;
        mag = 5 + floor * 1.5;
        def = 8 + floor;
        mdef = -1 + floor;
        spd = floor * 1.8;
        gold = static_cast<int>(hp * 1.5 * randomMultiplier(1.0, 2.0));
    }
    else if (floor <= 12) {
        category = "Undead";
        vector<string> names = { "Skeleton", "Ghoul", "Living Armor" };
        name = names[floor - 9];
        hp = 35 + (floor * 7);
        atk = floor;
        mag = 14 + floor * 3;
        def = 1;
        mdef = 14 + floor * 3;
        spd = 5 + floor * 5;
        gold = static_cast<int>(hp * 1.5 * randomMultiplier(1.0, 2.0));
    }
    else {
        category = "HigherDemon";
        vector<string> names = { "Ogre", "Vampire", "Arch Demon" };
        name = names[floor - 13];
        hp = 50 + (floor * 10);
        atk = 12 + floor * 3;
        mag = 12 + floor * 1.5;
        def = floor * 2;
        mdef = 20;
        spd = 7 + floor;
        gold = static_cast<int>(hp * 1.5 * randomMultiplier(1.0, 2.0));
    }

    bool isBoss = false;
    enemy = new Enemy(name, hp, atk, def, mag, mdef, spd, gold, category, isBoss);

    // Add attacks based on position in floor set (floors 1,5,9,13 = 1 attack, etc.)
    int floorInSet = ((floor - 1) % 4) + 1;

    // Clear default attacks
    enemy->attacks.clear();

    // Add attacks based on floor position
    if (floor <= 4) {
        // Beast attacks
        enemy->addAttack(Attack("Charge", 6, "Physical", 15));
        if (floorInSet >= 2) {
            enemy->addAttack(Attack("Stomp", 7, "Physical", 12));
        }
        if (floorInSet >= 3) {
            enemy->addAttack(Attack("Crunch", 8, "Physical", 10));
        }
    }
    else if (floor <= 8) {
        // Lower Demon attacks
        enemy->addAttack(Attack("Sneaky Stab", 7, "Physical", 15));
        if (floorInSet >= 2) {
            enemy->addAttack(Attack("Dark Bolt", 11, "Magic", 6));
        }
        if (floorInSet >= 3) {
            enemy->addAttack(Attack("Fire Ember", 13, "Magic", 5));
        }
    }
    else if (floor <= 12) {
        // Undead attacks
        enemy->addAttack(Attack("Bone Toss", 20, "Physical", 2));
        if (floorInSet >= 2) {
            enemy->addAttack(Attack("Ghost Ball", 14, "Magic", 20));
        }
        if (floorInSet >= 3) {
            enemy->addAttack(Attack("Hallowed Slash", 17, "Magic", 4));
        }
    }
    else {
        // Higher Demon attacks
        enemy->addAttack(Attack("Demon Claw", 20, "Physical", 15));
        if (floorInSet >= 2) {
            enemy->addAttack(Attack("Blood Magic", 30, "Magic", 12));
        }
        if (floorInSet >= 3) {
            enemy->addAttack(Attack("Infernal Blast", 35, "Magic", 3));
        }
    }

    return enemy;
}



void GameManager::setGoldGoal(int floor) {
    if (floor % 4 == 0) {
        goldGoal = -1;
    }
    else {
        goldGoal = 50 + (floor * 200) + (player.getGold());
    }
}

void GameManager::autoSaveGame() {
    saveManager.saveGame(player, currentFloor);
}

void GameManager::tryGiveAttackReward() {
    int attackId = -1;
    int chance = rand() % 100; // 0-99

    // Floor-based attack rewards
    if (currentFloor == 1 && chance < 50) {
        attackId = 4; // Heal - 50% chance
    }
    else if (currentFloor == 2 && chance < 30) {
        attackId = 2; // Vertical Slash - 30% chance
    }
    else if (currentFloor == 3 && chance < 25) {
        attackId = 5; // Reckless Charge - 25% chance
    }

    // If no reward, return
    if (attackId == -1) return;

    // Check if player already has this attack
    const auto& currentAttackIds = player.getAttackIds();
    if (find(currentAttackIds.begin(), currentAttackIds.end(), attackId) != currentAttackIds.end()) {
        cout << "\nYou already know " << allAttacks[attackId].getName() << "!\n";
        return;
    }

    // If player has less than 4 attacks, add directly
    if (currentAttackIds.size() < 4) {
        cout << "\n*** NEW ATTACK LEARNED! ***\n";
        cout << "You learned: " << allAttacks[attackId].getName() << "!\n";
        cout << "Power: " << allAttacks[attackId].getPower()
            << " | Type: " << allAttacks[attackId].getType()
            << " | Uses: " << allAttacks[attackId].getMaxPoints() << "\n";

        player.addAttackById(attackId);
        player.loadAttacksFromIds(player.getAttackIds(), allAttacks);
        return;
    }

    // Player has 4 attacks - must replace one
    cout << "\n*** NEW ATTACK AVAILABLE! ***\n";
    cout << "You found: " << allAttacks[attackId].getName() << "!\n";
    cout << "Power: " << allAttacks[attackId].getPower()
        << " | Type: " << allAttacks[attackId].getType()
        << " | Uses: " << allAttacks[attackId].getMaxPoints() << "\n";
    cout << "\nYour current attacks are full (4/4).\n";
    cout << "Would you like to replace an attack? (y/n): ";

    {
        std::string resp;
        if (!std::getline(cin, resp) || resp.empty()) {
            cout << "No input detected. Skipping replacement.\n";
            return;
        }
        char choice = resp[0];

        if (choice == 'y' || choice == 'Y') {
            cout << "\nCurrent Attacks:\n";
            for (size_t i = 0; i < player.getAttacks().size(); i++) {
                cout << i + 1 << ". " << player.getAttacks()[i].getName()
                    << " (Power: " << player.getAttacks()[i].getPower()
                    << ", Uses: " << player.getAttacks()[i].getMaxPoints() << ")\n";
            }
            cout << "Which attack would you like to replace? (1-4, 0 to cancel.): ";

            int replaceChoice;
            if (!readIntFromCin(replaceChoice)) {
                cout << "Invalid input! Canceling replacement.\n";
            }
            else if (replaceChoice >= 1 && replaceChoice <= 4) {
                replaceChoice--; // Convert to 0-indexed

                cout << "\nYou forgot " << player.getAttacks()[replaceChoice].getName() << "...\n";
                cout << "You learned " << allAttacks[attackId].getName() << "!\n";

                // Replace the attack ID
                vector<int> newAttackIds = player.getAttackIds();
                newAttackIds[replaceChoice] = attackId;
                player.loadAttacksFromIds(newAttackIds, allAttacks);
            }
            else {
                cout << "\nYou decided not to learn " << allAttacks[attackId].getName() << ".\n";
            }
        }
        else {
            cout << "\nYou decided not to learn " << allAttacks[attackId].getName() << ".\n";
        }
    }
}

GameManager::GameManager(const string& playerName)
    : player(playerName), currentFloor(1), goldGoal(50), bossFightWon(false) {
    initializeMasterLists();
    setGoldGoal(1);
    // Load starting attacks from master list
    player.loadAttacksFromIds(player.getAttackIds(), allAttacks);
}

void GameManager::startGame() {
    cout << "\nWelcome to the Tower, " << player.getName() << "!\n";
    cout << "Your goal is to climb all 16 floors and defeat the final boss.\n";
    cout << "Good luck!\n\n";

    gameLoop();
}

void GameManager::loadAndResume(const Player& loadedPlayer, int loadedFloor) {
    player = loadedPlayer;
    currentFloor = loadedFloor;
    setGoldGoal(currentFloor);

    cout << "\nResuming game for " << player.getName() << " on Floor " << currentFloor << "...\n";
    cout << "Current Gold: " << player.getGold() << "\n\n";

    gameLoop();
}

void GameManager::gameLoop() {
    while (currentFloor <= 16 && player.isAlive()) {
        // On boss floors, check if boss already defeated
        if (currentFloor % 4 == 0 && bossFightWon) {
            // Boss already defeated, only show "Proceed" option
            cout << "\n========== FLOOR " << currentFloor << " ==========\n";
            cout << "Boss has been defeated!\n";
            cout << "1. Proceed to next floor\n";
            cout << "2. View Inventory\n";
            cout << "3. View Status\n";
            cout << "4. Quit\n";
            cout << "==========================\n";
            cout << "Choose an action: ";

            int choice;
            if (!readIntFromCin(choice)) {
                cout << "Invalid input! Please enter a number.\n";
                continue;
            }

            switch (choice) {
            case 1:
                progressFloor();
                break;
            case 2:
                menu.showInventoryMenu(player, allTreasures);
                break;
            case 3:
                menu.showStatusMenu(player);
                break;
            case 4: {
                cout << "Remember, Quitting now will make you restart from the beggining of the current floor.\n";
                cout << "Are you sure? (y/n): ";
                std::string confirmLine;
                if (!std::getline(cin, confirmLine) || confirmLine.empty()) {
                    cout << "No input detected. Canceling quit.\n";
                    break;
                }
                char confirm = confirmLine[0];
                if (confirm == 'y' || confirm == 'Y') {
                    cout << "Thanks for playing!\n";
                    return;
                }
                break;
            }
            default:
                cout << "Invalid choice!\n";
            }
            continue; // Skip normal exploration menu
        }

        menu.showExplorationMenu(currentFloor, player.getGold(), goldGoal == -1 ? 0 : goldGoal);

        int choice;
        if (!readIntFromCin(choice)) {
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        switch (choice) {
        case 1: {
            Enemy* enemy = spawnEnemyForFloor(currentFloor);
            bool wasBoss = enemy->getIsBoss();
            BattleManager battle(player, *enemy, menu, currentFloor);
            battle.startBattle();

            // Only give rewards if player won
            if (player.isAlive()) {
                // Mark boss as defeated
                if (wasBoss) {
                    bossFightWon = true;
                }

                // Check for attack rewards after defeating regular enemies (not bosses)
                if (!wasBoss) {
                    tryGiveAttackReward();
                }

                // Give rewards if boss was defeated on floor 4
                if (currentFloor == 4 && wasBoss) {
                    cout << "\n========== BOSS DEFEATED! ==========\n";
                    cout << "The Three-Headed Cerberus has fallen!\n";
                    cout << "\nRewards obtained:\n";
                    cout << "- Hero's Shield (Passive Ability)\n";
                    cout << "- Ruby Carbuncle (+50 Gold)\n";
                    cout << "- Inferno Fire Blast (Ultimate Attack!)\n";
                    cout << "====================================\n";

                    player.addPassive(4); // Hero's Shield
                    player.addTreasure(2); // Ruby Carbuncle
                    player.addGold(50);

                    // Add Inferno Fire Blast (ID 3)
                    // Check if player needs to replace an attack
                    const auto& currentAttackIds = player.getAttackIds();
                    if (currentAttackIds.size() < 4) {
                        cout << "\nYou learned Inferno Fire Blast!\n";
                        cout << "A devastating magic attack with 50 power!\n";
                        player.addAttackById(3);
                        player.loadAttacksFromIds(player.getAttackIds(), allAttacks);
                    }
                    else {
                        // Must replace an attack
                        cout << "\nYour attacks are full (4/4). Choose an attack to replace (Or 0 to stop learning):\n";
                        for (size_t i = 0; i < player.getAttacks().size(); i++) {
                            cout << i + 1 << ". " << player.getAttacks()[i].getName()
                                << " (Power: " << player.getAttacks()[i].getPower()
                                << ", Uses: " << player.getAttacks()[i].getMaxPoints() << ")\n";
                        }
                        cout << "Replace which attack? (1-4): ";

                        int replaceChoice;
                        if (!readIntFromCin(replaceChoice)) {
                            cout << "Invalid input! Inferno Fire Blast was not learned.\n";
                        }
                        else if (replaceChoice >= 1 && replaceChoice <= 4) {
                            replaceChoice--;
                            cout << "\nYou forgot " << player.getAttacks()[replaceChoice].getName() << "...\n";
                            cout << "You learned Inferno Fire Blast!\n";

                            vector<int> newAttackIds = player.getAttackIds();
                            newAttackIds[replaceChoice] = 3;
                            player.loadAttacksFromIds(newAttackIds, allAttacks);
                        }
                        else {
                            cout << "\nInferno Fire Blast was not learned.\n";
                        }
                    }
                }
            }

            delete enemy;
            break;
        }
        case 2:
            menu.showInventoryMenu(player, allTreasures);
            break;
        case 3:
            menu.showStatusMenu(player);
            break;
        case 4:
            // Check if on boss floor and boss not defeated yet
            if (currentFloor % 4 == 0 && !bossFightWon) {
                cout << "You cannot proceed! You must defeat the boss first!\n";
            }
            else {
                progressFloor();
            }
            break;
        case 5: {
            cout << "Remember, Quitting now will make you restart from the beggining of the current floor.\n";
            cout << "Are you sure? (y/n): ";
            std::string confirmLine;
            if (!std::getline(cin, confirmLine) || confirmLine.empty()) {
                cout << "No input detected. Canceling quit.\n";
                break;
            }
            char confirm = confirmLine[0];
            if (confirm == 'y' || confirm == 'Y') {
                cout << "Thanks for playing!\n";
                return;
            }
            break;
        }
        default:
            cout << "Invalid choice!\n";
        }
    }

    if (currentFloor > 16) {
        cout << "\n!!! YOU WIN !!!\n";
        cout << "You have successfully climbed the Tower and defeated all bosses!\n";
        cout << "Congratulations, " << player.getName() << "!\n";
        saveManager.saveGame(player, currentFloor);
    }
}

void GameManager::progressFloor() {
    if (currentFloor % 4 == 0) {
        cout << "Boss floor cleared! Proceeding to next floor...\n";
        currentFloor++;
        bossFightWon = false; // Reset for next boss floor
        if (currentFloor <= 16) {
            // Increase max HP by 50
            player.setMaxHP(player.getMaxHP() + 50);
            player.heal(player.getMaxHP());
            // Restore attack points for the player at the start of the new floor
            for (auto& atk : player.attacks) {
                atk.restorePoints();
            }
            setGoldGoal(currentFloor);
            cout << "You have been healed to full HP!\n";
            cout << "Max HP increased by 50! New Max HP: " << player.getMaxHP() << "\n";
            cout << "Your attack uses have been restored for the new floor.\n";
            // Allocate floor-based free stat points
            int freePoints = getFreeStatPointsForFloor(currentFloor);
            if (freePoints > 0) {
                cout << "\n=== FLOOR REWARD ===\n";
                player.allocateStatPoints(freePoints);
            }
            autoSaveGame();
        }
        else {
            cout << "Final boss defeated!\n";
        }
    }
    else {
        if (player.getGold() >= goldGoal) {
            cout << "Gold goal reached! Proceeding to next floor...\n";
            currentFloor++;
            if (currentFloor <= 16) {
                // Increase max HP by 50
                player.setMaxHP(player.getMaxHP() + 50);
                player.heal(player.getMaxHP());
                // Restore attack points for the player at the start of the new floor
                for (auto& atk : player.attacks) {
                    atk.restorePoints();
                }
                setGoldGoal(currentFloor);
                cout << "You have been healed to full HP!\n";
                cout << "Max HP increased by 50! New Max HP: " << player.getMaxHP() << "\n";
                cout << "Your attack uses have been restored for the new floor.\n";
                // Allocate floor-based free stat points
                int freePoints = getFreeStatPointsForFloor(currentFloor);
                if (freePoints > 0) {
                    cout << "\n=== FLOOR REWARD ===\n";
                    player.allocateStatPoints(freePoints);
                }
                autoSaveGame();
            }
        }
        else {
            cout << "You need " << (goldGoal - player.getGold()) << " more gold!\n";
        }
    }
}