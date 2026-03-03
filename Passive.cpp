#include "Passive.h"

Passive::Passive(int pid, string n, string desc)
    : id(pid), name(n), description(desc) {
}

int Passive::getId() const {
    return id;
}

string Passive::getName() const {
    return name;
}

string Passive::getDescription() const {
    return description;
}