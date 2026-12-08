#include <bits/stdc++.h>

std::vector<std::vector<bool>> map;

int squares() {
    int total = 0;

    for (int y = 0; y < map.size() - 1; y++) {
        for (int x = 0; x < map[y].size() - 1; x++) {
            // Check how many squares start in this position
            if (!map[y][x]) continue;

            const int max_side = std::min(map.size() - y - 1, map[y].size() - x - 1);
            for (int side = 1; side <= max_side; side++) {
                if (!map[y + side][x + side]) continue;
                if (!map[y][x + side]) continue;
                if (!map[y + side][x]) continue;

                total++;
            }
        }
    }

    return total;
}

int main() {
    // Read map
    while (true) {
        std::string line;
        std::cin >> line;
        if (std::cin.eof())
            break;

        map.push_back(std::vector<bool>(line.size()));
        for (int i = 0; i < line.size(); i++) {
            map.back()[i] = line[i] == '#';
        }
    }

    // Find squares
    std::cout << squares() << std::endl;
    // Part 1: 355
}

