#include <bits/stdc++.h>

std::vector<std::vector<bool>> map;
#define WIDTH map[0].size()
#define HEIGHT map.size()

bool get(const int y, const int x) {
    if (x < 0 || x >= WIDTH || y < 0 || y >= HEIGHT) return false;
    return map[y][x];
}

int straight_squares() {
    int total = 0;

    for (int y = 0; y < map.size() - 1; y++) {
        for (int x = 0; x < map[y].size() - 1; x++) {
            // Check how many squares start in this position
            if (!map[y][x]) continue;

            const int max_side = std::min(map.size() - y - 1, map[y].size() - x - 1);
            for (int side = 1; side <= max_side; side++) {
                if (!map[y][x + side]) continue;
                if (!map[y + side][x + side]) continue;
                if (!map[y + side][x]) continue;

                total++;
            }
        }
    }

    return total;
}

int squares() {
    int total = 0;

    for (int y = 0; y < map.size() - 1; y++) {
        for (int x = 0; x < map[y].size() - 1; x++) {
            // Check how many squares start in this position
            if (!map[y][x]) continue;

            for (int dy = 0; dy <= HEIGHT - y - 1; dy++) {
                const int max_dx = std::max(HEIGHT - y - 1 - dy, WIDTH - x - 1);

                for (int dx = 1; dx <= max_dx; dx++) {
                    if (!get(y + dy, x + dx)) continue;
                    if (!get(y + dy + dx, x + dx - dy)) continue;
                    if (!get(y + dx, x - dy)) continue;

                    total++;
                }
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

    // Part 1: 355
    // Part 2: 1573
    std::println("{} {}", straight_squares(), squares());
}

