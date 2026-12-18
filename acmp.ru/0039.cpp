// acmp No 39 - Volosatyj biznes
#include <iostream>
#include <vector>
#include <algorithm>
#include <limits>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> c(n);
    for (int i = 0; i < n; ++i) {
        cin >> c[i];
    }

    const long long negative = numeric_limits<long long>::lowest();
    vector<long long> dp(n + 2, negative);
    dp[1] = 0;
    for (int i = 0; i < n; ++i) {
        vector<long long> next(n + 2, negative);
        for (int length = 1; length <= i + 1; ++length) {
            if (dp[length] == negative) continue;
            next[length + 1] = max(next[length + 1], dp[length]);
            next[1] = max(next[1], dp[length] + 1LL * c[i] * length);
        }
        dp.swap(next);
    }

    long long answer = 0;
    for (int length = 1; length <= n + 1; ++length) {
        answer = max(answer, dp[length]);
    }
    cout << answer;
    return 0;
}
