// acmp №153 · Монетки - 2
// https://acmp.ru/index.asp?main=task&id_task=153
// Сложность: 51%
//
// Примеры:
//   5 2 / 1 2 → 3
//   7 2 / 1 2 → -1
//   5 2 / 3 4 → 0

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

using Payment = pair<long long, int>;

void enumerate(const vector<int>& coins, int index, int end, long long remaining,
               int used, vector<Payment>& payments) {
    if (remaining < 0) {
        return;
    }
    if (index == end) {
        payments.emplace_back(remaining, used);
        return;
    }
    for (int copies = 0; copies <= 2; ++copies) {
        enumerate(coins, index + 1, end, remaining - copies * 1LL * coins[index],
                  used + copies, payments);
    }
}

int main() {
    long long target;
    int n;
    cin >> target >> n;
    vector<int> coins(n);
    long long total = 0;
    for (int& coin : coins) {
        cin >> coin;
        total += 2LL * coin;
    }

    if (total < target) {
        cout << -1 << '\n';
        return 0;
    }

    // Store the unpaid balance for each choice of coins from either half.
    vector<Payment> left, right;
    int middle = n / 2;
    enumerate(coins, 0, middle, target, 0, left);
    enumerate(coins, middle, n, target, 0, right);
    sort(right.begin(), right.end());

    int best = 2 * n + 1;
    for (auto [balance, used] : left) {
        long long needed = target - balance;
        auto match = lower_bound(right.begin(), right.end(), Payment{needed, 0});
        if (match != right.end() && match->first == needed) {
            best = min(best, used + match->second);
        }
    }
    cout << (best <= 2 * n ? best : 0) << '\n';
}
