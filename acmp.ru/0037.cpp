// acmp No 37 - Szhimayushchiy operator
#include <iostream>
using namespace std;

int main() {
    int n;
    double q;
    cin >> n >> q;

    bool result = true;
    for (int i = 0; i < n; ++i) {
        long long x1, y1, x2, y2;
        cin >> x1 >> y1 >> x2 >> y2;
        long long fromSquared = x1 * x1 + y1 * y1;
        long long toSquared = x2 * x2 + y2 * y2;
        if (toSquared > q * q * fromSquared) {
            result = false;
        }
    }

    cout << (result ? "Yes" : "No");
    return 0;
}
