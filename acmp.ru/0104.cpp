// acmp №104 · Шаблон
// https://acmp.ru/index.asp?main=task&id_task=104
// Сложность: 65%
//
// Примеры:
//   ABBCDA / A*CDA → YES

#include <iostream>
#include <string>
#include <utility>
#include <vector>

using namespace std;

int main() {
    string word, pattern;
    cin >> word >> pattern;
    if (word.find_first_of("?*") != string::npos) {
        swap(word, pattern);
    }

    // matches[j] tells whether the pattern consumed so far matches word[0..j).
    vector<bool> matches(word.size() + 1, false);
    matches[0] = true;
    for (char token : pattern) {
        if (token == '*') {
            for (size_t length = 1; length <= word.size(); ++length) {
                matches[length] = matches[length] || matches[length - 1];
            }
        } else {
            for (size_t length = word.size(); length > 0; --length) {
                matches[length] = matches[length - 1]
                               && (token == '?' || token == word[length - 1]);
            }
            matches[0] = false;
        }
    }

    cout << (matches.back() ? "YES" : "NO") << '\n';
}
