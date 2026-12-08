#include <bits/stdc++.h>

std::array<int, 1000> arr = {0};

int biggest_and_0() {
    int index = 0, max = arr[0];
    for (int i = 1; i < arr.size(); i++) {
        if (arr[i] > max) {
            max = arr[i];
            index = i;
        }
    }

    arr[index] = 0;
    return index;
}

int main() {
    while (!std::cin.eof()) {
        int x;
        std::cin >> x;
        arr[x]++;
    }

    int a = biggest_and_0();
    int b = biggest_and_0();
    int c = biggest_and_0();
    std::cout << a * b * c << std::endl;
}

