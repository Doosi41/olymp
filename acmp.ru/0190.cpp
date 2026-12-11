// acmp №190 · По размещению!
// https://acmp.ru/index.asp?main=task&id_task=190
// Сложность: 56%
//
// Примеры:
//   3 2 / 3 2 → 6
//   6 4 / 1 3 2 5 → 14

#include <iostream>
#include <vector>

using namespace std;

int main() {
    int n, k;
    cin >> n >> k;
    vector<long long> block(k, 1);
    for (int i = k - 2; i >= 0; --i) {
        block[i] = block[i + 1] * (n - i - 1);
    }

    vector<bool> used(n + 1);
    long long rank = 1;
    for (int i = 0; i < k; ++i) {
        int value;
        cin >> value;
        for (int smaller = 1; smaller < value; ++smaller) {
            if (!used[smaller]) {
                rank += block[i];
            }
        }
        used[value] = true;
    }
    cout << rank << '\n';
}
