#include "Metus.h"

Metus::Metus()
    : Enemy("The Death Mage, Metus", 600, 12, 3, 60, 60, 70, 600, "Undead", true) {
    // Add boss-specific attacks
    attacks.clear();
    attacks.push_back(Attack("Staff Strike", 40, "Physical", 3));
    attacks.push_back(Attack("Spectral Curse", 28, "Magic", 40));
    attacks.push_back(Attack("Hallowed Legacy", 34, "Magic", 8));
    attacks.push_back(Attack("Ultimate: Song of the Dead", 400, "Magic", 2));
}