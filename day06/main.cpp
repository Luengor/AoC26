#include <bits/stdc++.h>
#include <csignal>
#include <ranges>
#include <glm/glm.hpp>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/string_cast.hpp>

struct Node {
    bool set = false;
    std::vector<int> adj = {};

    void link(int n) {
        this->adj.push_back(n);
        this->set = true;
    }

    void unlink(int n) {
        auto index = std::find(this->adj.begin(), this->adj.end(), n);
        adj.erase(index);
    }
};

struct Graph {
    std::vector<Node> nodes;

    void add_node(int n) {
        if (this->nodes.size() <= n)
            this->nodes.resize(n + 1, {false, {}});
        this->nodes[n].set = true;
    }

    void remove_node(int n) {
        for (int other : this->nodes[n].adj) {
            this->nodes[other].unlink(n);
        }
        this->nodes[n] = {false, {}};
    }

    void add_link(int a, int b) {
        this->add_node(a);
        this->add_node(b);

        this->nodes[a].link(b);
        this->nodes[b].link(a);
    }

    void print() {
        for (auto &n : this->nodes) {
            if (!n.set) continue;
            std::println("Node {}: ", &n - &this->nodes[0]);
            for (auto &a : n.adj) {
                std::print("  {}", a);
            }
            std::println("");
        }
    }
};

using map_t = std::vector<std::vector<int>>;

bool backtrack(int from_i, int y, int x, bool front, map_t &map, std::set<int> &used,
               const Graph &G) {

    // If under the map, we are done
    if (y == map.size())
        return true;

    bool is_x_edge = x == 0 || x == map[0].size() - 1;
    bool is_y_edge = y == 0 || y == map.size() - 1;
    bool is_edge = is_x_edge || is_y_edge;
    bool is_corner = (is_x_edge && is_y_edge);

    int con_count = is_corner ? 2 : (is_edge ? 3 : 4);

    // Get next coordinates
    int next_x = x, next_y = y;
    bool next_front = front;
    if (front) {
        // Moving left to right, top to bottom
        if (x == map[0].size() - 1) {
            // Come down
            next_x = x;
            next_y = y + 1;
            next_front = false;
        } else {
            // Keep right
            next_x = x + 1;
        }
    } else {
        // Moving right to left, top to bottom 
        if (x == 0) {
            // Come down
            next_x = x;
            next_y = y + 1;
            next_front = true;
        } else {
            // Keep left
            next_x = x - 1;
        }
    }

    // Iterate adjacency nodes
    auto &adj = G.nodes[from_i].adj;
    for (auto n : adj) {
        // Skip if wrong number of connections
        if (G.nodes[n].adj.size() != con_count) continue;

        // Skip if already used
        if (used.contains(n)) continue;

        // Check if the node on top of it (if any and if the previous isn't the top) also includes it
        if (y > 0 && !is_x_edge) {
            int top = map[y - 1][x];
            if (top != -1) {
                auto &top_adj = G.nodes[top].adj;
                if (!std::ranges::contains(top_adj, n)) continue;
            }
        }

        // Backtrack
        used.insert(n);
        map[y][x] = n;

        if (backtrack(n, next_y, next_x, next_front, map, used, G))
            return true;
        
        map[y][x] = -1;
        used.erase(n);
    }

    return false;
}

map_t get_map(Graph g) {
    // Find the square side
    const auto light_count = std::ranges::count_if(g.nodes, [](auto &n) { return n.set; });
    const auto side = (int)std::sqrt(light_count);

    map_t map(side, std::vector<int>(side, -1));
    std::set<int> used;

    // Try the top left corner and backtrack from there
    for (int i = 1; i < g.nodes.size(); i++) {
        if (!g.nodes[i].set) continue;

        // not a corner
        if (g.nodes[i].adj.size() != 2) continue;

        map[0][0] = i;
        used.insert(i);

        bool found = backtrack(i, 0, 1, true, map, used, g);
        if (found)
            return map;

        map[0][0] = -1;
        used.erase(i);
    }

    throw std::runtime_error("No solution found");
}

glm::vec2 find_coords(int id, map_t &m) {
    for (int y = 0; y < m.size(); y++) {
        for (int x = 0; x < m[0].size(); x++) {
            if (m[y][x] == id)
                return {x, y};
        }
    }
    throw std::runtime_error("ID not found");
}

void flip(map_t &map) {
    for (int y = 0; y < map.size(); y++) {
        std::reverse(map[y].begin(), map[y].end());
    }
}

void rotate(map_t &map) {
    map_t map_copy = map;

    for (int y = 0; y < map.size(); y++) {
        for (int x = 0; x < map[0].size(); x++) {
            map[y][x] = map_copy[map.size() - 1 - x][y];
        }
    }

}

int main() {
    Graph g;

    for (std::string line; std::getline(std::cin, line);) {
        int dash_index = line.find('-');
        int from = std::stoi(line.substr(0, dash_index));
        std::string others = line.substr(dash_index + 1);
        const auto numbers = others |
                           std::ranges::views::split(',') |
                           std::ranges::views::transform([](auto &&r) -> int {
                const auto data = std::string(r.data(), r.size());
                return std::stoi(data);
        }) | std::ranges::to<std::vector>();

        for (auto i : numbers) {
            g.add_link(from, i);
        }
    }

    auto map = get_map(g);

    // Part 1: 770
    std::println("{}", map[map.size() / 2][map[0].size() / 2]);

    // Part 2
    std::vector<glm::vec2> coords = {
        {47, 30},
        {29, 59},
        {56, 35},
    };

    for (int i = 0; i < 8; i++, rotate(map)) {
        if (i == 4) flip(map);
        
        bool valid = true;
        glm::vec2 offset;
        for (int c = 0; c < coords.size(); c++) {
            const auto cs = find_coords(c + 1, map);
            if (c == 0) {
                offset = coords[c] - cs;
            }

            std::println("T{} {}: {}", i, c + 1, glm::to_string(cs + offset));

            if (cs + offset != coords[c])
                valid = false;
        }

        std::println();

        if (valid)
            break;
    }

    glm::vec2 offset = coords[0] - find_coords(1, map);

    const int to_find = 2026;
    const auto final_coords = find_coords(to_find, map) + offset;
    std::cout << glm::to_string(final_coords) << std::endl;
    // 45,53
}

