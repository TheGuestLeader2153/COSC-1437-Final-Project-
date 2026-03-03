#include "Pompey.h"

Pompey::Pompey()
    : Enemy("Overlord of the Tower, Pompey", 1067, 100, 50, 50, 50, 100, 1067, "HigherDemon", true) {
    // Add boss-specific attacks
    attacks.clear();
    attacks.push_back(Attack("Demon Blades", 40, "Physical", 300));
    attacks.push_back(Attack("Apocalyptical Rift", 60, "Magic", 140));
    attacks.push_back(Attack("Dimensional Slam", 70, "Physical", 60));
    attacks.push_back(Attack("Ultimate: Tower Collapse", 800, "Physical", 2));
}