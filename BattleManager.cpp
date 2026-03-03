#include "BattleManager.h"
#include <iostream>
#include <algorithm>
//CHANGE MARKER
#include "InputUtils.h"
using namespace std;

bool BattleManager::hasPassive(int passiveId) {
    const auto& passives = player.getPassives();
    for (int id : passives) {
        if (id == passiveId) return true;
    }
    return false;
}

void BattleManager::applyPassiveEffects(int& damage, const Attack& atk, bool isPlayerDefending) {
    if (!isPlayerDefending) return; // Only apply when player is defending

    // Passive 1: Thick Skin - Reduces physical damage by 30%
    if (hasPassive(1) && atk.getType() == "Physical") {
        damage = damage * 0.7;
        cout << "[Thick Skin] Physical damage reduced by 30%!\n";
    }

    // Passive 2: Magic Shield - Reduces magic damage by 30%
    if (hasPassive(2) && atk.getType() == "Magic") {
        damage = damage * 0.7;
        cout << "[Magic Shield] Magic damage reduced by 30%!\n";
    }

    // Passive 4: Hero's Shield - Nullifies damage based on uses (floor / 4)
    if (hasPassive(4) && heroShieldUses > 0) {
        damage = 0;
        heroShieldUses--;
        cout << "[Hero's Shield] Attack completely nullified! (Uses remaining: " << heroShieldUses << ")\n";
    }
}

int BattleManager::calculateDamage(Character& attacker, Character& defender, const Attack& atk) {
    // damage = (Power * Attack / Defense)/2 + 1

    int attackStat = atk.getType() == "Physical" ? attacker.getAtk() : attacker.getMag();
    int defenseStat = atk.getType() == "Physical" ? defender.getDef() : defender.getMDef();

    // Prevent division by zero
    if (defenseStat == 0) defenseStat = 1;

    int damage = (atk.getPower() * attackStat / defenseStat)/2 + 1;

    // Minimum damage is 1
    return max(1, damage);
}

BattleManager::BattleManager(Player& p, Enemy& e, Menu& m, int floor)
    : player(p), enemy(e), menu(m), currentFloor(floor) {
    playerTurnFirst = player.getSpd() >= enemy.getSpd();

    // Calculate Hero's Shield uses based on floor / 4
    heroShieldUses = hasPassive(4) ? (currentFloor / 4) : 0;

    // Passive 3: Swift - Increases speed by 2 (apply at start)
    if (hasPassive(3)) {
        player.increaseStat("spd", 2);
        playerTurnFirst = player.getSpd() >= enemy.getSpd(); // Recalculate turn order
        cout << "[Swift] Speed increased by 2!\n";
    }
}

void BattleManager::startBattle() {
    cout << "\n!!! Battle Start !!!\n";
    cout << "--- Enemy Status ---\n";
    cout << "Name: " << enemy.getName() << "\n";
    cout << "HP: " << enemy.getHP() << "\n";
    cout << "ATK: " << enemy.getAtk() << " | DEF: " << enemy.getDef() << "\n";
    cout << "MAG: " << enemy.getMag() << " | MDEF: " << enemy.getMDef() << "\n";
    cout << "SPD: " << enemy.getSpd() << "\n";

    // Show enemy attack list and remaining uses
    const auto& eAttacks = enemy.getAttacks();
    if (!eAttacks.empty()) {
        cout << "Attacks:\n";
        for (size_t i = 0; i < eAttacks.size(); ++i) {
            cout << "  " << i + 1 << ". " << eAttacks[i].getName()
                 << " (Power: " << eAttacks[i].getPower()
                 << ", Uses: " << eAttacks[i].getPoints() << ")\n";
        }
    }

    // Display active passives
    const auto& passives = player.getPassives();
    if (!passives.empty()) {
        cout << "Active Passives: ";
        if (hasPassive(1)) cout << "[Thick Skin] ";
        if (hasPassive(2)) cout << "[Magic Shield] ";
        if (hasPassive(3)) cout << "[Swift] ";
        if (hasPassive(4)) cout << "[Hero's Shield x" << heroShieldUses << "] ";
        cout << "\n";
    }

    while (player.isAlive() && enemy.isAlive()) {
        if (playerTurnFirst) {
            playerTurn();
            if (enemy.isAlive()) enemyTurn();
        }
        else {
            enemyTurn();
            if (player.isAlive()) playerTurn();
        }
    }

    if (player.isAlive()) {
        cout << "\nVictory! You defeated " << enemy.getName() << "!\n";
        cout << "Gold gained: " << enemy.getGoldReward() << "\n";
        player.addGold(enemy.getGoldReward());
    }
    else {
        cout << "\nDefeat! You were defeated by " << enemy.getName() << ".\n";
    }
}

void BattleManager::playerTurn() {
    cout << "\n--- Your Turn ---\n";
    menu.showAttackMenu(player);
    cout << "Choose attack (1-" << player.getAttacks().size() << "): ";

    int choice;
    if (!readIntFromCin(choice)) {
        cout << "Invalid input! Turn skipped.\n";
        return;
    }
    choice--;

    if (choice >= 0 && choice < (int)player.getAttacks().size()) {
        Attack& atk = const_cast<Attack&>(player.getAttacks()[choice]);
        if (atk.canUse()) {
            // Check for special attacks
            if (atk.getName() == "Heal") {
                // Heal special effect: heals player based on magic stat
                int healAmount = (player.getMag() * 3) + 5; // Base heal formula
                player.heal(healAmount);
                cout << player.getName() << " used " << atk.getName() << "!\n";
                cout << "Restored " << healAmount << " HP!\n";
                cout << "Your HP: " << player.getHP() << "/" << player.getMaxHP() << "\n";
                atk.useAttack();
            }
            else {
                // Normal attack
                int damage = calculateDamage(player, enemy, atk);
                cout << player.getName() << " used " << atk.getName() << "!\n";
                cout << "Damage dealt: " << damage << "\n";
                enemy.takeDamage(damage);
                atk.useAttack();
                cout << "Enemy HP: " << enemy.getHP() << "\n";

                // Reckless Charge recoil damage
                if (atk.getName() == "Reckless Charge") {
                    int recoil = player.getMaxHP() * 0.1; // 10% of max HP
                    if (recoil < 1) recoil = 1; // Minimum 1 damage
                    player.takeDamage(recoil);
                    cout << player.getName() << " took " << recoil << " recoil damage!\n";
                    cout << "Your HP: " << player.getHP() << "/" << player.getMaxHP() << "\n";
                }
            }
        }
        else {
            cout << "Out of points for this attack!\n";
        }
    }
    else {
        cout << "Invalid choice!\n";
    }
}

void BattleManager::enemyTurn() {
    cout << "\n--- Enemy Turn ---\n";

    // Check if enemy has any attacks with points left
    vector<int> availableAttacks;
    for (size_t i = 0; i < enemy.getAttacks().size(); i++) {
        if (enemy.getAttacks()[i].canUse()) {
            availableAttacks.push_back(i);
        }
    }

    // If no attacks available, enemy can't do anything
    if (availableAttacks.empty()) {
        cout << enemy.getName() << " has no attacks left and struggles helplessly!\n";
        return;
    }

    // Prefer using Enemy::chooseAttackIndex() which now selects only usable attacks
    int atkIdx = enemy.chooseAttackIndex();

    // Fallback: if chooseAttackIndex returned -1 (no usable attacks) or an out-of-range index,
    // fall back to the previously computed availableAttacks vector.
    if (atkIdx == -1) {
        cout << enemy.getName() << " has no attacks left and struggles helplessly!\n";
        return;
    }

    Attack& atk = const_cast<Attack&>(enemy.getAttacks()[atkIdx]);

    // Defensive check: if for any reason this attack has no points, try to pick another from availableAttacks
    if (!atk.canUse()) {
        if (availableAttacks.empty()) {
            cout << enemy.getName() << " has no attacks left and struggles helplessly!\n";
            return;
        }
        int randomIndex = rand() % availableAttacks.size();
        atkIdx = availableAttacks[randomIndex];
        atk = const_cast<Attack&>(enemy.getAttacks()[atkIdx]);
        if (!atk.canUse()) {
            cout << enemy.getName() << " has no attacks left and struggles helplessly!\n";
            return;
        }
    }
    int damage = calculateDamage(enemy, player, atk);

    // Apply passive effects to damage
    applyPassiveEffects(damage, atk, true);

    cout << enemy.getName() << " used " << atk.getName() << "!\n";
    cout << "Damage dealt: " << damage << "\n";
    player.takeDamage(damage);
    atk.useAttack();
    cout << "Your HP: " << player.getHP() << "\n";
}