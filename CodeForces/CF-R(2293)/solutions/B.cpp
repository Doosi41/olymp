#include <iostream>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int tests;
    std::cin >> tests;
    while (tests--) {
        int n, k;
        std::cin >> n >> k;
        if (k > n + 1) {
            std::cout << "NO\n";
            continue;
        }

        std::cout << "YES\n" << n + 1 << "\n1";
        for (int bit = 0; bit < n; ++bit) {
            // Toggle the current XOR bit off and the next bit on.
            std::cout << ' ' << (3LL << bit);
        }
        std::cout << '\n';
    }
}
