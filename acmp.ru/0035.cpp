// acmp No 35 - Konechnye avtomaty
#include <iostream>
using namespace std;

int main() {
    int k;
    cin >> k;
    while (k--) {
        long long n, m;
        cin >> n >> m;
        long long d = 19LL * m
                    + ((n + 239LL) * (n + 366LL)) / 2LL;
        cout << d << '\n';
    }
    return 0;
}
