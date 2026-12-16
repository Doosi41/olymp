#include <bits/stdc++.h>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    cin >> t;
    while (t--) {
        int n;
        long long x;
        cin >> n >> x;
        vector<long long> a(n);
        for (auto &v : a) cin >> v;

        vector<long long> ans(n);
        for (int i = 1; i <= n; i++) {
            long long best = 0;
            // вставляем x в позицию p (0..i) массива a[0..i-1]
            for (int p = 0; p <= i; p++) {
                long long cur = -1, sum = 0;
                for (int j = 0; j <= i; j++) {
                    long long val;
                    if (j < p)       val = a[j];
                    else if (j == p) val = x;
                    else             val = a[j - 1];
                    cur = max(cur, val);
                    sum += cur;
                }
                best = max(best, sum);
            }
            ans[i - 1] = best;
        }

        for (int i = 0; i < n; i++) {
            cout << ans[i] << (i + 1 < n ? ' ' : '\n');
        }
    }
    return 0;
}