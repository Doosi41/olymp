#include <iostream>
using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int t;
    if (!(cin >> t)) return 0;

    while (t--) {
        int n;
        cin >> n;

        long long ans = -1;

        for (int i = 0; i < n; i++) {
            long long x;
            cin >> x;

            if (x % 3 != 2 && (ans == -1 || x < ans)) {
                ans = x;
            }
        }

        cout << ans << '\n';
    }

    return 0;
}