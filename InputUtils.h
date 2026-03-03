#ifndef INPUT_UTILS_H
#define INPUT_UTILS_H

#include <string>
#include <iostream>
#include <sstream>

// Reads a single line from std::cin and parses it as an int.
// Returns true on success and sets out; returns false on invalid input.
inline bool readIntFromCin(int &out) {
    std::string line;
    if (!std::getline(std::cin, line)) return false;
    // Trim leading/trailing spaces
    size_t start = line.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return false;
    size_t end = line.find_last_not_of(" \t\r\n");
    std::string trimmed = line.substr(start, end - start + 1);

    std::istringstream ss(trimmed);
    int val;
    if (!(ss >> val)) return false;
    // Ensure no trailing garbage
    char c;
    if (ss >> c) return false;
    out = val;
    return true;
}

#endif
