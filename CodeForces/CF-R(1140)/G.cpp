#include <bits/stdc++.h>
using namespace std;

using ll = long long;
const int MOD = 1000000007;
const int N = 5000000;

int phi[N + 1];

ll cube(ll x) {
    return x * x % MOD * x % MOD;
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    for (int i = 1; i <= N; i++)
        phi[i] = i;

    for (int i = 2; i <= N; i++) {
        if (phi[i] == i) {
            for (int j = i; j <= N; j += i)
                phi[j] -= phi[j] / i;
        }
    }

    int t;
    cin >> t;

    while (t--) {
        int n;
        cin >> n;

        ll ans = 0;

        for (int d = 1; d <= n; d++) {
            ll m = n / d;
            ll a = m / 2;
            ll b = (m + 1) / 2;

            ll val = cube(m);

            ll p = phi[d];
            if (d % 2 == 0)
                p *= 2;

            ans = (ans + phi[d] * val) % MOD;
            ans = (ans + p * cube(b)) % MOD;
        }

        cout << ans << '\n';
    }

    return 0;
}