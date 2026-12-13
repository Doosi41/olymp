#include <iostream>
#include <string>

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);

    int tests;
    std::cin >> tests;
    while (tests--) {
        int n;
        std::string switches, initial, target;
        std::cin >> n;
        if (n > 1) std::cin >> switches;
        std::cin >> initial >> target;

        char counted = '1';
        int balance = 0;
        for (int i = 0; i < n; ++i) {
            // Each S reverses the encoding, making every legal press a swap.
            if (i > 0 && switches[i - 1] == 'S') {
                counted = (counted == '1' ? '0' : '1');
            }
            balance += (initial[i] == counted) - (target[i] == counted);
        }
        std::cout << (balance == 0 ? "YES" : "NO") << '\n';
    }
}
