#include <bits/stdc++.h>

const char ANY = '?';
const std::string LETTERS = "roygbv";

std::string get_min_pattern(const std::string &barcode) {
    // Try different sizes until it matches
    std::vector<char> pattern;
    pattern.reserve(barcode.size());

    for (int size = 1; size < barcode.size(); size++) {
        // Increase the pattern size
        pattern.clear();
        pattern.resize(size, ANY);

        bool valid = true;

        // Scroll the pattern through the barcode
        for (int i = 0; i < barcode.size(); i++) {
            // Skip if any
            if (barcode[i] == ANY)
                continue;

            // Copy it
            if (pattern[i % size] == ANY) {
                pattern[i % size] = barcode[i];
                continue;
            }

            // If they don't match, break
            if (pattern[i % size] != barcode[i]) {
                valid = false;
                break;
            }
        }

        if (valid)
            return std::string(pattern.begin(), pattern.end());
    }

    return barcode;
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

    // Part 2
    std::string all_lines = std::accumulate(
        lines.begin(), lines.end(), std::string{""},
        [&](const std::string &a, const std::string &b) { return a + b; });
    std::println("{}", get_min_pattern(all_lines).size());
}
