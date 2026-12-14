#include <bits/stdc++.h>

int main() {
    // Read input
    std::string line;

    std::getline(std::cin, line);
    std::string password = line.substr(6);
    std::getline(std::cin, line);
    int start = std::stoi(line.substr(16));
    std::getline(std::cin, line);
    int length = std::stoi(line.substr(17));

    for (int i = 0; password.size() < start + length; i++) {
        auto subs = password.substr(i, i + 1);
        std::reverse(subs.begin(), subs.end());
        password += subs;
    }

    std::println("{}", password.substr(start - 1, length));
    // Part 1: mhsvkpmhfdvksdpm
}

