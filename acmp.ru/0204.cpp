// acmp №204 · Циклическая строка
// https://acmp.ru/index.asp?main=task&id_task=204
// Сложность: 53%
//
// Примеры:
//   abababa → 2

#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    string word;
    cin >> word;
    int length = static_cast<int>(word.size());
    vector<int> border(length);
    for (int i = 1; i < length; ++i) {
        int match = border[i - 1];
        while (match > 0 && word[i] != word[match]) {
            match = border[match - 1];
        }
        if (word[i] == word[match]) {
            ++match;
        }
        border[i] = match;
    }

    // The period may end in a partial repetition.
    cout << (length == 0 ? 0 : length - border.back()) << '\n';
}
