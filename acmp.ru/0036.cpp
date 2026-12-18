// acmp No 36 - Postulat Bertrana
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cin >> n;
    int limit = 2 * n;
    vector<bool> prime(limit + 1, true);
    if (limit >= 0) prime[0] = false;
    if (limit >= 1) prime[1] = false;

    for (int p = 2; p * p <= limit; ++p) {
        if (prime[p]) {
            for (int j = p * p; j <= limit; j += p) {
                prime[j] = false;
            }
        }
    }

    int answer = 0;
    for (int p = n + 1; p < limit; ++p) {
        if (prime[p]) {
            ++answer;
        }
    }
    cout << answer;
    return 0;
}
