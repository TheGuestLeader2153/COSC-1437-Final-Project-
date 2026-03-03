#include <iostream>
#include <cstdlib>
#include <ctime>
#include <fstream>
#include "GameManager.h"
#include "Menu.h"
#include "SaveManager.h"
#include "InputUtils.h"

using namespace std;

int main() {
    srand(time(0));

    while (true) {
        Menu menu;
        menu.showMainMenu();

        int choice;
        // Use safe line-based input to avoid cin fail-state loops
        if (!readIntFromCin(choice)) {
            cout << "Invalid input! Please enter a number.\n";
            continue;
        }

        switch (choice) {
        case 1: {
            cout << "Enter your character name: ";
            string name;
            getline(cin, name);

            GameManager game(name);
            game.startGame();
            break;
        }
        case 2: {
            SaveManager saveManager;
            if (!saveManager.saveFileExists()) {
                cout << "No save file found! Please start a new game first.\n";
                break;
            }

            cout << "Loading game...\n";

            // Load the player name first to create proper Player object
            ifstream tempFile("savegame.txt");
            string savedName;
            getline(tempFile, savedName);
            tempFile.close();

            Player loadedPlayer(savedName);
            int loadedFloor;
            vector<int> loadedAttackIds;

            if (saveManager.loadGame(loadedPlayer, loadedFloor, loadedAttackIds)) {
                GameManager game(savedName);
                // Load attacks from IDs using master list
                loadedPlayer.loadAttacksFromIds(loadedAttackIds, game.getAllAttacks());
                game.loadAndResume(loadedPlayer, loadedFloor);
            }
            else {
                cout << "Failed to load game. File may be corrupted.\n";
            }
            break;
        }
        case 3:
            cout << "\n=== INSTRUCTIONS ===\n";
            cout << "Climb the 16-floor tower by defeating enemies and collecting gold.\n";
            cout << "THERE IS NO MANUAL SAVE, INSTEAD PROGRESSING A FLOOR AUTOSAVES\n";
            cout << "Each floor has a gold goal to reach (except boss floors).\n";
            cout << "Boss floors are at floors 4, 8, 12, and 16.\n";
            cout << endl;
            cout << "\n--- GAMEPLAY ---\n";
            cout << "1. Battle Enemy - Fight the enemy on this floor for gold\n";
            cout << "2. View Inventory - Check your treasures and gold\n";
            cout << "3. View Status - Check your character stats\n";
            cout << "4. Attempt to Proceed - Try to go to the next floor\n";
            cout << "   When proceeding, you can choose to raise your stats\n";
            cout << "ex. by inputting 1 10 after finishing floor 1, I can get 10 points added to my attack stat\n";
            cout << "5. Quit - Exits the game, sending you back to main menu\n";
            cout << endl;
            cout << "\n--- COMBAT ---\n";
            cout << "Each attack has limited uses per floor.\n";
            cout << "Damage = (Power * Attack / Defense)/2 + 1\n";
            cout << "Speed determines who goes first in battle.\n";
            cout << "Defeat all enemies to gain gold and proceed.\n";
            cout << endl;
            cout << "\n--- PROGRESSION ---\n";
            cout << "Collect enough gold to reach the goal on each floor.\n";
            cout << "Boss floors require defeating the boss instead.\n";
            cout << "You are healed to full HP between floors, and move points are also restored.\n";
            cout << "====================\n";
            break;
        case 4:
            cout << "Thanks for playing Tower Ascender!\n";
            return 0;
        default:
            cout << "Invalid choice!\n";
            break;
        }
    }

    return 0;
}