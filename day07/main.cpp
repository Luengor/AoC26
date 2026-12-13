#include <bits/stdc++.h>
#include <glm/glm.hpp>
#include <stdexcept>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/hash.hpp>
#include <variant>

template <class... Ts> struct overloaded : Ts... {
    using Ts::operator()...;
};
template <class... Ts> overloaded(Ts...) -> overloaded<Ts...>;


struct Offset {
    std::string name;
    glm::vec2 offset;
};

struct Between {
    std::string a;
    std::string b;
};

struct OnSide {
    std::string center;
    std::string other;
};

using Location = std::variant<glm::vec2, Offset, Between, OnSide>;

struct Map {
    std::unordered_map<std::string, std::vector<Location>> map;

    bool is_solved(const std::string &key) {
        if (!map.contains(key)) return false;
        return std::holds_alternative<glm::vec2>(this->map[key][0]);
    }

    void add_location(const std::string &key, const Location &location) {
        if (this->is_solved(key)) return;

        if (!map.contains(key)) {
            map[key] = {};
        }

        map[key].push_back(location);
    }

    glm::vec2 get_pos(const std::string &key) {
        assert(this->is_solved(key));
        return std::get<glm::vec2>(this->map[key][0]);
    }

    void place(const std::string &key, const glm::vec2 &pos) {
        this->map[key] = {pos};
    }

    void offset(const std::string &key, const Offset &offset) {
        this->add_location(key, offset);
        this->add_location(offset.name, Offset{key, -offset.offset});
    }

    void between(const std::string &key, const Between &between) {
        this->add_location(key, between);
        this->add_location(between.a, OnSide{key, between.b});
        this->add_location(between.b, OnSide{key, between.a});
    }

    void solve() {
        for (bool done_something = true; done_something;) {
            done_something = false;

            for (auto &[key, _] : this->map) {
                done_something |= this->solve_key(key);
            }
        }
    }

    void print_all() {
        for (auto &[key, _] : this->map) {
            this->print(key);
        }
    }

    void print(const std::string &key) {
        std::println("{}:", key);
        for (auto &loc : this->map[key]) {
            std::visit(overloaded{[&](glm::vec2 &at) {
                                      std::println("  is at {},{}", at.x, at.y);
                                  },
                                  [&](Offset &offset) {
                                      std::println("  is {},{} from {}",
                                                   offset.offset.x,
                                                   offset.offset.y, offset.name);
                                  },
                                  [&](Between &between) {
                                      std::println("  is between {} and {}", between.a, between.b);
                                  },
                                  [&](OnSide &side) {
                                      std::println("  is opposite to {} from {}", side.other, side.center);
                                  }},
                       loc);
        }
    }

    bool solve_key(const std::string &key) {
        if (this->is_solved(key)) return false;
        auto &values = this->map[key];

        for (int i = 0; i < values.size(); i++) {
            auto &value = values[i];

            auto solved = std::visit(overloaded{
                    [&](const Offset &offset) {
                        if (is_solved(offset.name)) {
                            this->place(key, this->get_pos(offset.name) + offset.offset);
                            return true;
                        }
                        return false;
                    },
                    [&](const Between &between) {
                        if (is_solved(between.a) && is_solved(between.b)) {
                            this->place(key, (this->get_pos(between.a) + this->get_pos(between.b)) * 0.5f); 
                            return true;
                        }

                        // Check for an offset rule with a or b
                        for (auto &loc : values) {
                            if (std::holds_alternative<Offset>(loc)) {
                                auto offset = std::get<Offset>(loc);
                                if (offset.name == between.a) {
                                    std::println("{} between {} and {}; also {},{} from {}", key, between.a, between.b, offset.offset.x, offset.offset.y, offset.name);
                                    std::println("Setting new rule: {} is {},{} from {}", key, -offset.offset.x, -offset.offset.y, between.b);
                                    this->offset(key, {between.b, -offset.offset});
                                    this->map[key].erase(std::next(this->map[key].begin(), i));
                                    return true;
                                }

                                if (offset.name == between.b) {
                                    std::println("{} between {} and {}; also {},{} from {}", key, between.a, between.b, offset.offset.x, offset.offset.y, offset.name);
                                    std::println("Setting new rule: {} is {},{} from {}", key, -offset.offset.x, -offset.offset.y, between.a);
                                    this->offset(key, {between.a, -offset.offset});
                                    this->map[key].erase(std::next(this->map[key].begin(), i));
                                    return true;
                                }
                            }
                        }

                        return false;
                    },
                    [&](const OnSide &side) {
                        if (is_solved(side.center) && is_solved(side.other)) {
                            this->place(key, this->get_pos(side.center) - this->get_pos(side.other)); 
                            return true;
                        }

                        // Check for an offset rule with a or b
                        for (auto &loc : values) {
                            if (std::holds_alternative<Offset>(loc)) {
                                auto offset = std::get<Offset>(loc);
                                if (offset.name == side.other) {
                                    std::println("{} is oposite to {} from {}; also {},{} from {}", key, side.other, side.center, offset.offset.x, offset.offset.y, offset.name);
                                    std::println("Setting new rule: {} is {},{} from {}", key, offset.offset.x * 0.5, offset.offset.y * 0.5, side.center);
                                    this->offset(key, {side.center, offset.offset * 0.5f});
                                    this->map[key].erase(std::next(this->map[key].begin(), i));
                                    return true;
                                }

                                if (offset.name == side.center) {
                                    std::println("{} is oposite to {} from {}; also {},{} from {}", key, side.other, side.center, offset.offset.x, offset.offset.y, offset.name);
                                    std::println("Setting new rule: {} is {},{} from {}", key, offset.offset.x * 0.5, offset.offset.y * 0.5, side.center);
                                    this->offset(key, {side.other , offset.offset * 2.0f});
                                    this->map[key].erase(std::next(this->map[key].begin(), i));
                                    return true;
                                }
                            }
                        }

                        return false;
                    },
                    [&](const glm::vec2 &pos) {
                        throw std::runtime_error("Unreachable type on solve_key overload");
                        return false;
                    }}, value);

            if (solved)
                return true;
        }

        return false;
    }
};

int main() {
    auto map = Map();

    const auto at_regex = std::regex(R"((\w+) is at (\d+),(\d+))");
    const auto dist_regex = std::regex(R"((\w+) is (.)(\d+),(.)(\d+) from (\w+))");
    const auto between_regex = std::regex(R"((\w+) is between (\w+) and (\w+))");

    for (std::string line; std::getline(std::cin, line);) {
        // Check if the line matches the "at" pattern
        if (std::smatch match; std::regex_match(line, match, at_regex)) {
            const auto name = match[1].str();
            const auto x = std::stoi(match[2].str());
            const auto y = std::stoi(match[3].str());

            map.place(name, {x, y});
            continue;
        }

        // Check if the line matches the "distance" pattern
        if (std::smatch match; std::regex_match(line, match, dist_regex)) {
            const auto name = match[1].str();
            const auto x_sign = match[2].str() == "+" ? 1 : -1;
            const auto x_offset = std::stoi(match[3].str());
            const auto y_sign = match[4].str() == "+" ? 1 : -1;
            const auto y_offset = std::stoi(match[5].str());
            const auto other_name = match[6].str();

            map.offset(name, Offset{other_name, glm::vec2(x_sign * x_offset, y_sign * y_offset)});

            continue;
        }

        // Check if the line matches the "between" pattern
        if (std::smatch match; std::regex_match(line, match, between_regex)) {
            const auto name = match[1].str();
            const auto a_name = match[2].str();
            const auto b_name = match[3].str();

            map.between(name, Between{a_name, b_name});
            continue;
        }

        // No match found
        throw std::runtime_error("Invalid input line: " + line);
    }

    // "Solve" the locations
    map.solve();

    // Print location of SHOVEL
    if (map.is_solved("SHOVEL")) {
        const auto shovel = glm::ivec2(map.get_pos("SHOVEL"));
        std::println("SHOVEL is at {},{}", shovel.x, shovel.y);
        // Part 1: 19379,10762
    }

    // Print location of X 
    if (map.is_solved("X")) {
        const auto X = glm::ivec2(map.get_pos("X"));
        std::println("X is at {},{}", X.x, X.y);
    } else {
        map.print_all();
    }
}

