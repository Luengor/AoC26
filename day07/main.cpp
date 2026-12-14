#include <bits/stdc++.h>
#include <glm/glm.hpp>
#include <stdexcept>
#define GLM_ENABLE_EXPERIMENTAL
#include <glm/gtx/hash.hpp>
#include <variant>
#include <Eigen/Sparse>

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

using Location = std::variant<glm::vec2, Offset, Between>;

int main() {
    const auto at_regex = std::regex(R"((\w+) is at (\d+),(\d+))");
    const auto dist_regex = std::regex(R"((\w+) is (.)(\d+),(.)(\d+) from (\w+))");
    const auto between_regex = std::regex(R"((\w+) is between (\w+) and (\w+))");

    std::vector<std::pair<std::string, Location>> locations;
    std::unordered_map<std::string, int> unknonws;

    for (std::string line; std::getline(std::cin, line);) {
        // Check if the line matches the "at" pattern
        if (std::smatch match; std::regex_match(line, match, at_regex)) {
            const auto name = match[1].str();
            const auto x = std::stoi(match[2].str());
            const auto y = std::stoi(match[3].str());

            locations.emplace_back(name, glm::vec2(x, y));
            if (!unknonws.contains(name))
                unknonws[name] = unknonws.size();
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

            locations.emplace_back(name, Offset{other_name, glm::vec2(x_sign * x_offset, y_sign * y_offset)});
            if (!unknonws.contains(name))
                unknonws[name] = unknonws.size();

            if (!unknonws.contains(other_name))
                unknonws[other_name] = unknonws.size();

            continue;
        }

        // Check if the line matches the "between" pattern
        if (std::smatch match; std::regex_match(line, match, between_regex)) {
            const auto name = match[1].str();
            const auto a_name = match[2].str();
            const auto b_name = match[3].str();

            locations.emplace_back(name, Between{a_name, b_name});
            if (!unknonws.contains(name))
                unknonws[name] = unknonws.size();
            if (!unknonws.contains(a_name))
                unknonws[a_name] = unknonws.size();
            if (!unknonws.contains(b_name))
                unknonws[b_name] = unknonws.size();

            continue;
        }

        // No match found
        throw std::runtime_error("Invalid input line: " + line);
    }

    // "Solve" the locations
    std::vector<Eigen::Triplet<double>> triplets;
    triplets.reserve(locations.size() * 2);
    Eigen::VectorXd b(locations.size() * 2);  // x and y
    b.setZero();
    
    for (int half_row = 0; half_row < locations.size(); half_row++) {
        const auto& [name, location] = locations[half_row];
        const auto main_unknown = unknonws.at(name);

        // Set based on the location type
        std::visit(overloaded{
            [&](const glm::vec2& pos) {
                triplets.emplace_back(half_row * 2, main_unknown * 2, 1);
                triplets.emplace_back(half_row * 2 + 1, main_unknown * 2 + 1, 1);
                b[half_row * 2] = pos.x;
                b[half_row * 2 + 1] = pos.y;
            },
            [&](const Offset& offset) {
                const auto other_unknown = unknonws.at(offset.name);

                // X
                triplets.emplace_back(half_row * 2, main_unknown * 2, 1);
                triplets.emplace_back(half_row * 2, other_unknown * 2, -1);
                b[half_row * 2] = offset.offset.x;

                // Y
                triplets.emplace_back(half_row * 2 + 1, main_unknown * 2 + 1, 1);
                triplets.emplace_back(half_row * 2 + 1, other_unknown * 2 + 1, -1);
                b[half_row * 2 + 1] = offset.offset.y;
            },
            [&](const Between& between) {
                const auto a_unknown = unknonws.at(between.a);
                const auto b_unknown = unknonws.at(between.b);

                // Set it as: -main + a/2 + b/2 = 0
                // X
                triplets.emplace_back(half_row * 2, main_unknown * 2, -1);
                triplets.emplace_back(half_row * 2, a_unknown * 2, 0.5);
                triplets.emplace_back(half_row * 2, b_unknown * 2, 0.5);

                // Y
                triplets.emplace_back(half_row * 2 + 1, main_unknown * 2 + 1, -1);
                triplets.emplace_back(half_row * 2 + 1, a_unknown * 2 + 1, 0.5);
                triplets.emplace_back(half_row * 2 + 1, b_unknown * 2 + 1, 0.5);

            }
        }, location);
    }

    // Build matrix
    Eigen::SparseMatrix<double> A(locations.size() * 2, unknonws.size() * 2);
    A.setFromTriplets(triplets.begin(), triplets.end());

    Eigen::SparseMatrix<double> AtA = A.transpose() * A;   // one sparse matmul
    Eigen::VectorXd Atb = A.transpose() * b;

    Eigen::ConjugateGradient<Eigen::SparseMatrix<double>,
                            Eigen::Lower|Eigen::Upper,
                            Eigen::IncompleteCholesky<double>> cg;
    cg.setTolerance(1e-10);
    cg.compute(AtA);
    Eigen::VectorXd x = cg.solve(Atb);

    const auto shovel_index = unknonws.at("SHOVEL");
    std::cout << "SHOVEL is at: (" << x[shovel_index * 2] << ", " << x[shovel_index * 2 + 1] << ")\n";

    const auto X_index = unknonws.at("X");
    std::cout << "X is at: (" << x[X_index * 2] << ", " << x[X_index * 2 + 1] << ")\n";
}

