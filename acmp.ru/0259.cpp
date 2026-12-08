// acmp №259 · A-функция от строчки
// https://acmp.ru/index.asp?main=task&id_task=259
// Сложность: 59%
//
// Примеры:
//   5 / aabaa → 1 2 0 1 5

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    string text;
    cin >> n >> text;
    string reversed(text.rbegin(), text.rend());
    string joined = text + '#' + reversed;
    int length = static_cast<int>(joined.size());

    // Each reversed prefix is a suffix on the right side of the separator.
    vector<int> z(length);
    int left = 0, right = 0;
    for (int i = 1; i < length; ++i) {
        if (i < right) {
            z[i] = min(right - i, z[i - left]);
        }
        while (i + z[i] < length && joined[z[i]] == joined[i + z[i]]) {
            ++z[i];
        }
        if (i + z[i] > right) {
            left = i;
            right = i + z[i];
        }
    }

    for (int prefix = 1; prefix <= n; ++prefix) {
        if (prefix > 1) {
            cout << ' ';
        }
        cout << z[length - prefix];
    }
    cout << '\n';
}
