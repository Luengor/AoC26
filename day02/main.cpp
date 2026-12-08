#include <bits/stdc++.h>

const std::string PATTERN = "roygbv";

int distance(int pos, char c) {
    int c_pos = PATTERN.find(c);
    int mod_pos = pos % 6;
    return (c_pos > mod_pos) ? c_pos - mod_pos : (6 + c_pos) - mod_pos; 
}

void run_program(const std::string &line) {
    int pos = 0;
    char current = 'r';

    for (char c : line) {
        pos += distance(pos, c);
        current = c;
    }

    std::cout << pos << std::endl;
}

void max_program(const std::string &line) {
    std::array<int, 6> counts = {0};
    for (char c : line) {
        counts[PATTERN.find(c)]++;
    }

    // Number of 'r'
    int total = counts[0] * 6;
    int skip = 1; 

    for (int i = counts.size() - 1; i > 0; i--) {
        // Skip if no
        if (counts[i] == 0) {
            skip++;
            continue;
        }

        // If yes, substract the number of skips and reset
        total -= skip;
        skip = 0;

        // Add this count * 6
        total += counts[i] * 6;

        skip += 1;
    }

    std::cout << total << std::endl;
}

int main() {
    while (true) {
        std::string line;
        std::cin >> line;

        if (std::cin.eof()) break;

        // run_program(line);
        max_program(line);
    }

    // Part 1: 3485
    // Part 2: 6013
}

