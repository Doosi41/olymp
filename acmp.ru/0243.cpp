// acmp №243 · Маскарад
// https://acmp.ru/index.asp?main=task&id_task=243
// Сложность: 63%
//
// Примеры:
//   2 14 / 7 9 6 10 / 7 8 6 10 → 88
//   1 20 / 1 1 1 1 → -1

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    int stores, required;
    cin >> stores >> required;
    constexpr int infinity = 1'000'000'000;
    // All quantities at or above the requirement share the same state.
    vector<int> best(required + 1, infinity);
    best[0] = 0;
    for (int i = 0; i < stores; ++i) {
        int regular, threshold, discounted, stock;
        cin >> regular >> threshold >> discounted >> stock;
        vector<int> next = best;
        for (int have = 0; have < required; ++have) {
            if (best[have] == infinity) {
                continue;
            }
            for (int buy = 1; buy <= stock; ++buy) {
                int quantity = min(required, have + buy);
                int price = buy * (buy < threshold ? regular : discounted);
                next[quantity] = min(next[quantity], best[have] + price);
            }
        }
        best.swap(next);
    }
    cout << (best.back() == infinity ? -1 : best.back()) << '\n';
}
