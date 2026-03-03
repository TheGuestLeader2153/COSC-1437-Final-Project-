#include "Avarus.h"

Avarus::Avarus()
    : Enemy("Chieftain of the Lower Tribes, Avarus", 400, 26, 17, 12, 5, 1, 400, "LowerDemon", true) {
    // Add boss-specific attacks
    attacks.clear();
    attacks.push_back(Attack("Demon Slab", 14, "Physical", 15));
    attacks.push_back(Attack("Dark Ritual", 24, "Magic", 6));
    attacks.push_back(Attack("Roll", 16, "Physical", 5));
    attacks.push_back(Attack("Ultimate: Heavy Slam", 200, "Physical", 1));//ultimate
}