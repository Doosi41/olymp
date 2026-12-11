// acmp №299 · Волейбол
// https://acmp.ru/index.asp?main=task&id_task=299
// Сложность: 56%
//
// Примеры:
//   25:12 → 1251677700
//   20:25 → 1761039350070
//   25:23 → 16123801841550

#include <algorithm>
#include <cstdlib>
#include <iostream>

using namespace std;

int main() {
    int first, second;
    char colon;
    cin >> first >> colon >> second;
    long long ways[41][41]{};
    ways[0][0] = 1;
    for (int a = 0; a <= first; ++a) {
        for (int b = 0; b <= second; ++b) {
            if (max(a, b) >= 25 && abs(a - b) >= 2) {
                continue;
            }
            if (a < first) {
                ways[a + 1][b] += ways[a][b];
            }
            if (b < second) {
                ways[a][b + 1] += ways[a][b];
            }
        }
    }
    cout << ways[first][second] << '\n';
}
