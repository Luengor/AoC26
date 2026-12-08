#include <bits/stdc++.h>

const std::string PATTERN = "roygbv";

int distance(int pos, char c) {
    int c_pos = PATTERN.find(c);
    int mod_pos = pos % 6;
    return (c_pos > mod_pos) ? c_pos - mod_pos : (6 + c_pos) - mod_pos; 
}

void doline(const std::string &line) {
    int pos = 0;
    char current = 'r';

    for (char c : line) {
        pos += distance(pos, c);
        current = c;
    }

    std::cout << pos << std::endl;
}

int main() {
    while (true) {
        std::string line;
        std::cin >> line;

        if (std::cin.eof()) break;
        doline(line);
    }

    // Part 1: 3485
}

