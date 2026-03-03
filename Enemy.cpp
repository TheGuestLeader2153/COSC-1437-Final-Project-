#include "Enemy.h"
#include <cstdlib>

Enemy::Enemy(string n, int h, int a, int d, int m, int md, int s,
    int gold, string cat, bool boss)
    : Character(n, h, a, d, m, md, s), goldReward(gold), category(cat), isBoss(boss) {
    attacks.push_back(Attack("Claw", 6, "Physical", 15));
}

int Enemy::getGoldReward() const {
    return goldReward;
}

string Enemy::getCategory() const {
    return category;
}

bool Enemy::getIsBoss() const {
    return isBoss;
}

int Enemy::chooseAttackIndex() const {
    // Build a list of usable attacks (points > 0)
    vector<int> available;
    for (size_t i = 0; i < attacks.size(); i++) {
        if (attacks[i].canUse()) available.push_back((int)i);
    }

    if (available.empty()) return -1;
    return available[rand() % available.size()];
}