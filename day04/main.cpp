#include <algorithm>
#include <bits/stdc++.h>
#include <numeric>
#include <stdexcept>

using std::for_each;
using std::transform;

const char ANY = '?';
const std::string LETTERS = "roygbv";

#define IS(pos, v) (barcode[pos] == (v) || barcode[pos] == ANY)

std::string get_min_pattern(const std::string &barcode) {
    std::queue<std::string> open;

    // Add the first patterns to open
    for_each(LETTERS.begin(), LETTERS.end(), [&](char c) { open.push({c}); });

    // Solve
    while (!open.empty()) {
        // Pop first
        std::string pattern = open.front();
        open.pop();

        // Check if its valid
        bool valid = true;
        for (int i = 0; i < barcode.size(); i++) {
            if (!IS(i, pattern[i % pattern.size()])) {
                valid = false;
                break;
            }
        }

        if (valid)
            return pattern;

        // Add one more letter to pattern
        char next = barcode[pattern.size()];
        if (next != ANY) {
            open.push(pattern + next);
            continue;
        }

        // If ? -> add all possibilites
        for_each(LETTERS.begin(), LETTERS.end(),
                 [&](char c) { open.push(pattern + c); });
    }

    throw std::runtime_error("unreachable");
}

int main() {
    std::vector<std::string> lines;

    while (true) {
        std::string line;
        std::cin >> line;
        if (std::cin.eof())
            break;
        lines.push_back(line);
    }

    // Part 1
    std::vector<std::string> patterns(lines.size());
    auto v = std::accumulate(lines.begin(), lines.end(), 0,
                             [&](int total, const std::string &s) {
                                 return total + get_min_pattern(s).size();
                             });
    std::println("{}", v);
}
