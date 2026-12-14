#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int tests;
    std::cin >> tests;
    while (tests--) {
        int n;
        std::string typed;
        std::cin >> n >> typed;

        int passwords = 0;
        for (int i = 0; i < n; ++i) {
            if (typed[i] == typed[i + 1] && (i == 0 || typed[i - 1] != typed[i])) {
                ++passwords;
            }
        }
        std::cout << passwords << '\n';
    }
}
