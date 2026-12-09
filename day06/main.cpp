#include <bits/stdc++.h>
#include <ranges>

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

int get_center_id(Graph g) {
    // Find the "center one" by removing nodes with not a lot of conections until 1 remains
    while (true) {
        // Find the max amount of conections
        int max = -1, index = -1;
        for (int i = 0; i < g.nodes.size(); i++) {
            auto &n = g.nodes[i];
            if (n.set && (int)n.adj.size() > max) {
                max = n.adj.size();
                index = i;

                if (max == 4) break;
            }
        }

        if (max == 0)
            return index;

        // Remove all nodes that don't meet the max
        std::vector<int> to_remove;
        for (int i = 0; i < g.nodes.size(); i++) {
            auto &n = g.nodes[i];
            if (n.adj.size() < max)
                to_remove.push_back(i);
        }

        for (int n : to_remove) {
            g.remove_node(n);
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

    // Part 1: 770
    std::println("{}", get_center_id(g));
}

