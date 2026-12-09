#include <bits/stdc++.h>
#include <numeric>


struct Button {
    enum class Type {
        Number,
        Mult,
        Div,
        Switch,
        Oct,
        Bksp
    };

    Type type;
    int digit1;
    int digit2;

    static Button parse(const std::string &text) {
        if (text == "oct")
            return {Type::Oct, 0, 0};
        if (text == "bksp")
            return {Type::Bksp, 0, 0};
        if (text[0] == '*')
            return {Type::Mult, text[1] - '0', 0};
        if (text[0] == '/')
            return {Type::Div, text[1] - '0', 0};
        if (text[1] == '-' && text[2] == '>')
            return {Type::Switch, text[0] - '0', text[3] - '0'};

        return {Type::Number, text[0] - '0', 0};
    }

    int apply(int value) const {
        switch (type) {
            case Type::Number:
                return value * 10 + digit1;
            case Type::Mult:
                return value * digit1;
            case Type::Div:
                return value / digit1;
            case Type::Switch: {
                    std::string value_string = std::to_string(value);
                    std::replace(value_string.begin(), value_string.end(), '0' + this->digit1, '0' + this->digit2);
                    return std::stoi(value_string);
                }
            case Type::Oct:
                {
                    std::ostringstream o;
                    o << std::oct << value;
                    return std::stoi(o.str());
                }

            case Type::Bksp:
                return value / 10;
        }
        throw std::runtime_error("Unknown button type");
    }
};

void dfs(int value, int curr_depth, std::unordered_set<int> &sums, const std::vector<Button> &buttons, int max_depth) {
    // Base case
    if (curr_depth >= max_depth)
        return;

    // Try all buttons
    for (auto &button : buttons) {
        const int new_value = button.apply(value);
        sums.emplace(new_value);
        dfs(new_value, curr_depth + 1, sums, buttons, max_depth);
    }
}

void sum_in_X(const std::vector<Button> &buttons, int depth) {
    std::unordered_set<int> sums;
    sums.emplace(0);
    dfs(0, 0, sums, buttons, depth);

    // Sum all sums
    std::vector<int> nums(sums.begin(), sums.end());
    std::sort(nums.begin(), nums.end());
    int total = std::accumulate(sums.begin(), sums.end(), 0);
    std::println("{}", total);
}

void dfs2(int value, std::unordered_set<int> &sums, const std::vector<Button> &buttons) {
    // Try all buttons
    for (auto &button : buttons) {
        const int new_value = button.apply(value);

        // Skip if over 9999
        if (new_value > 9999)
            continue;

        // Skip if already on sums
        if (sums.contains(new_value))
            continue;

        sums.emplace(new_value);
        dfs2(new_value, sums, buttons);
    }
}

void sum_all_distinct(const std::vector<Button> &buttons) {
    std::unordered_set<int> sums;
    sums.emplace(0);
    dfs2(0, sums, buttons);

    // Sum all sums
    std::vector<int> nums(sums.begin(), sums.end());
    std::sort(nums.begin(), nums.end());
    int total = std::accumulate(sums.begin(), sums.end(), 0);
    std::println("{}", total);
}

int main() {
    std::vector<Button> buttons;

    while (true) {
        std::string button;
        std::cin >> button;
        if (std::cin.eof())
            break;

        std::string button_text = button.substr(1, button.size() - 2);
        // Create button
        buttons.push_back(Button::parse(button_text));
    }

    // Send to sum_in_3
    // Part 1: 19034
    sum_in_X(buttons, 3);

    // Send to sum_all_distinct 
    // Part 2: 41401153 
    sum_all_distinct(buttons);
}

