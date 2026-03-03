#include "Menu.h"
#include <iostream>

using namespace std;

void Menu::showMainMenu() {
    cout << "\n========== TOWER ASCENDER ==========\n";
    cout << "1. Start New Game\n";
    cout << "2. Load Game\n";
    cout << "3. Instructions\n";
    cout << "4. Exit\n";
    cout << "====================================\n";
    cout << "Choose an option: ";
}

void Menu::showStatusMenu(const Character& c) {
    cout << "\n--- Status ---\n";
    cout << "Name: " << c.getName() << "\n";
    cout << "HP: " << c.getHP() << "/" << c.getMaxHP() << "\n";
    cout << "ATK: " << c.getAtk() << " | DEF: " << c.getDef() << "\n";
    cout << "MAG: " << c.getMag() << " | MDEF: " << c.getMDef() << "\n";
    cout << "SPD: " << c.getSpd() << "\n";
}

void Menu::showAttackMenu(const Character& c) {
    cout << "\n--- Available Attacks ---\n";
    const auto& attacks = c.getAttacks();
    for (size_t i = 0; i < attacks.size(); i++) {
        cout << i + 1 << ". " << attacks[i].getName()
            << " (Power: " << attacks[i].getPower()
            << ", Points: " << attacks[i].getPoints() << ")\n";
    }
}

void Menu::showInventoryMenu(const Player& p, const vector<Treasure>& treasures) {
    cout << "\n--- Inventory ---\n";
    cout << "Gold: " << p.getGold() << "\n";
    const auto& inv = p.getInventory();
    if (inv.empty()) {
        cout << "Inventory is empty.\n";
    }
    else {
        for (size_t i = 0; i < inv.size(); i++) {
            if ((size_t)inv[i] < treasures.size()) {
                cout << i + 1 << ". " << treasures[inv[i]].getName()
                    << " (Gold: " << treasures[inv[i]].getGoldValue() << ")\n";
            }
        }
    }
}

void Menu::showExplorationMenu(int floor, int gold, int goldGoal) {
    cout << "\n========== FLOOR " << floor << " ==========\n";
    cout << "Gold: " << gold << " / " << goldGoal << "\n";
    cout << "1. Battle Enemy\n";
    cout << "2. View Inventory\n";
    cout << "3. View Status\n";
    cout << "4. Attempt to Proceed\n";
    cout << "5. Quit\n";
    cout << "==========================\n";
    cout << "Choose an action: ";
}

void Menu::displayMessage(const string& msg) {
    cout << msg << "\n";
}