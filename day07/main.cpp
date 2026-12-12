#include <bits/stdc++.h>
#include <glm/glm.hpp>
#include <variant>

struct Offset {
    std::string name;
    glm::vec2 offset;
};

struct Between {
    std::string a;
    std::string b;
};

using Location = std::variant<glm::vec2, Offset, Between>;

std::unordered_map<std::string, Location> map;

#define is_solved(key) std::holds_alternative<glm::vec2>(map[key])
#define is_solved_v(value) std::holds_alternative<glm::vec2>(value)
#define get(key) std::get<glm::vec2>(map[key])

bool solve(const std::string &key) {
    auto &value = map[key];

    if (is_solved_v(value))
        return false;

    // Offset
    if (std::holds_alternative<Offset>(value)) {
        auto offset = std::get<Offset>(value);
        solve(offset.name);
        map[key] = get(offset.name) + offset.offset;
        return true;
    }

    // Between
    auto between = std::get<Between>(value);
    solve(between.a);
    solve(between.b);
    map[key] = (get(between.a) + get(between.b)) * 0.5f; 
    return true;
}

int main() {
    const auto at_regex = std::regex(R"((\w+) is at (\d+),(\d+))");
    const auto dist_regex = std::regex(R"((\w+) is (.)(\d+),(.)(\d+) from (\w+))");
    const auto between_regex = std::regex(R"((\w+) is between (\w+) and (\w+))");

    for (std::string line; std::getline(std::cin, line);) {
        // Check if the line matches the "at" pattern
        if (std::smatch match; std::regex_match(line, match, at_regex)) {
            const auto name = match[1].str();
            const auto x = std::stoi(match[2].str());
            const auto y = std::stoi(match[3].str());
            map[name] = glm::vec2(x, y);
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

            map[name] = Offset{other_name, glm::vec2(x_sign * x_offset, y_sign * y_offset)};
            continue;
        }

        // Check if the line matches the "between" pattern
        if (std::smatch match; std::regex_match(line, match, between_regex)) {
            const auto name = match[1].str();
            const auto a_name = match[2].str();
            const auto b_name = match[3].str();

            map[name] = Between{a_name, b_name};
            continue;
        }

        // No match found
        throw std::runtime_error("Invalid input line: " + line);
    }

    // "Solve" the locations
    bool done_something = true;
    while (done_something) {
        done_something = false;

        for (auto &[key, _] : map) {
            if (solve(key))
                done_something = true;
        }
    }

    // Print location of SHOVEL
    const auto shovel = glm::ivec2(get("SHOVEL"));
    std::println("{},{}", shovel.x, shovel.y);
    // Part 1: 19379,10762
}

