#include "Player.h"
#include "InputUtils.h"
#include <iostream>
#include <sstream>

using namespace std;

Player::Player(const string& pName)
    : Character(pName, 50, 5, 5, 5, 5, 1), gold(0) {
    // Store starting attack IDs instead of Attack objects
    attackIds.push_back(0); // Slash
    attackIds.push_back(1); // Fireball
    
}

void Player::addTreasure(int tid) {
    inventory.push_back(tid);
}

int Player::getGold() const {
    return gold;
}

void Player::addGold(int amount) {
    gold += amount;
}

void Player::setGold(int amount) {
    gold = amount;
}

void Player::addPassive(int passiveId) {
    passives.push_back(passiveId);
}

const vector<int>& Player::getPassives() const {
    return passives;
}

const vector<int>& Player::getInventory() const {
    return inventory;
}

void Player::addAttackById(int attackId) {
    if (attackIds.size() < 4 && find(attackIds.begin(), attackIds.end(), attackId) == attackIds.end()) {
        attackIds.push_back(attackId);
    }
}

const vector<int>& Player::getAttackIds() const {
    return attackIds;
}

void Player::loadAttacksFromIds(const vector<int>& ids, const vector<Attack>& masterList) {
    attacks.clear();
    attackIds = ids;
    for (int id : ids) {
        if (id >= 0 && id < (int)masterList.size()) {
            attacks.push_back(masterList[id]);
        }
    }
}

// Setters for loading saved data
void Player::setHP(int h) {
    hp = h;
}

void Player::setMaxHP(int mh) {
    maxHp = mh;
}

void Player::setAtk(int a) {
    atk = a;
}

void Player::setDef(int d) {
    def = d;
}

void Player::setMag(int m) {
    mag = m;
}

void Player::setMDef(int md) {
    mdef = md;
}

void Player::setSpd(int s) {
    spd = s;
}

void Player::allocateStatPoints(int points) {
    cout << "\n=== FREE STAT POINTS ===\n";
    cout << "You have " << points << " points to allocate.\n";
    cout << "Current Stats: ATK(" << atk << ") DEF(" << def << ") MAG(" << mag 
         << ") MDEF(" << mdef << ") SPD(" << spd << ")\n\n";

    int remaining = points;
    while (remaining > 0) {
        cout << "\nRemaining points: " << remaining << "\n";
        cout << "1. Increase ATK\n";
        cout << "2. Increase DEF\n";
        cout << "3. Increase MAG\n";
        cout << "4. Increase MDEF\n";
        cout << "5. Increase SPD\n";
        cout << "6. Confirm and finish\n";
        cout << "Choose (1-6): ";


            std::string input;
            if (!std::getline(std::cin, input) || input.empty()) {
                cout << "Invalid input! Please try again.\n";
                continue;
            }

            // Parse input: "choice" or "choice amount"
            std::istringstream iss(input);
            int choice, amount = 1;
            if (!(iss >> choice)) {
                cout << "Invalid input! Please try again.\n";
                continue;
            }
            iss >> amount;  // Try to read second value, defaults to 1 if not present

            // Validate choice
            if (choice < 1 || choice > 6) {
                cout << "Invalid choice! Please try again.\n";
                continue;
            }

            // Handle confirm option
            if (choice == 6) {
                cout << "You have " << remaining << " points remaining. Are you sure? (y/n): ";
                std::string resp;
                if (!std::getline(std::cin, resp) || resp.empty()) {
                    continue;
                }
                if (resp[0] == 'y' || resp[0] == 'Y') {
                    remaining = 0;  // Exit loop
                }
                continue;
            }

            // Validate amount
            if (amount < 1 || amount > remaining) {
                cout << "Invalid input! Amount must be between 1 and " << remaining << ".\n";
                continue;
            }

            // Apply stat increase
            switch (choice) {
            case 1:
                atk += amount;
                remaining -= amount;
                cout << "ATK increased by " << amount << " to " << atk << "! (" << remaining << " points left)\n";
                break;
            case 2:
                def += amount;
                remaining -= amount;
                cout << "DEF increased by " << amount << " to " << def << "! (" << remaining << " points left)\n";
                break;
            case 3:
                mag += amount;
                remaining -= amount;
                cout << "MAG increased by " << amount << " to " << mag << "! (" << remaining << " points left)\n";
                break;
            case 4:
                mdef += amount;
                remaining -= amount;
                cout << "MDEF increased by " << amount << " to " << mdef << "! (" << remaining << " points left)\n";
                break;
            case 5:
                spd += amount;
                remaining -= amount;
                cout << "SPD increased by " << amount << " to " << spd << "! (" << remaining << " points left)\n";
                break;
            }
    }
    cout << "\nFinal Stats: ATK(" << atk << ") DEF(" << def << ") MAG(" << mag 
         << ") MDEF(" << mdef << ") SPD(" << spd << ")\n";
}
