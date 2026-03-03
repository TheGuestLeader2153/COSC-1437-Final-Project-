#include "Attack.h"

Attack::Attack(const string& n, int pw, const string& t, int pts)
    : name(n), power(pw), points(pts), maxPoints(pts), type(t) {
}

string Attack::getName() const {
    return name;
}

int Attack::getPower() const {
    return power;
}

string Attack::getType() const {
    return type;
}

int Attack::getPoints() const {
    return points;
}

int Attack::getMaxPoints() const {
    return maxPoints;
}

bool Attack::canUse() const {
    return points > 0;
}

void Attack::useAttack() {
    if (points > 0) points--;
}

void Attack::restorePoints() {
    points = maxPoints;
}