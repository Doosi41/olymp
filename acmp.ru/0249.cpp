// acmp №249 · Скобки
// https://acmp.ru/index.asp?main=task&id_task=249
// Сложность: 50%
//
// Примеры:
//   {(}) → 2
//   ([{}]) → 0

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

bool pair_matches(char opening, char closing) {
    return (opening == '(' && closing == ')')
        || (opening == '[' && closing == ']')
        || (opening == '{' && closing == '}');
}

int main() {
    string text;
    cin >> text;
    int n = static_cast<int>(text.size());
    vector<vector<int>> minimum(n + 1, vector<int>(n + 1));
    for (int left = n - 1; left >= 0; --left) {
        for (int right = left + 1; right <= n; ++right) {
            // Insert a mate for the first character, or pair it with an existing one.
            minimum[left][right] = 1 + minimum[left + 1][right];
            for (int mate = left + 1; mate < right; ++mate) {
                if (pair_matches(text[left], text[mate])) {
                    minimum[left][right] = min(minimum[left][right],
                        minimum[left + 1][mate] + minimum[mate + 1][right]);
                }
            }
        }
    }
    cout << minimum[0][n] << '\n';
}
