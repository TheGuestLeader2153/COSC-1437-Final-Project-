#include "Cerberus.h"

Cerberus::Cerberus()
    : Enemy("Three-Headed Cerberus", 200, 14, 10, 10, 10, 15, 200, "Beast", true) {
    // Add boss-specific attacks
    attacks.clear();
    attacks.push_back(Attack("Triple Bite", 12, "Physical", 15));
    attacks.push_back(Attack("Infernal Roar", 14, "Magic", 12));
    attacks.push_back(Attack("Bestial Stomp", 16, "Physical", 10));
    attacks.push_back(Attack("Ultimate: Inferno Fire Blast", 100, "Magic", 1)); //ultimate move
}