#include "Treasure.h"

Treasure::Treasure(const string& n, int value, const string& desc, int tid)
    : name(n), goldValue(value), description(desc), id(tid) {
}

int Treasure::getId() const {
    return id;
}

int Treasure::getGoldValue() const {
    return goldValue;
}

string Treasure::getName() const {
    return name;
}

string Treasure::getDescription() const {
    return description;
}