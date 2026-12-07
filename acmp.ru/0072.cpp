// acmp №72 · Анаграмма
// https://acmp.ru/index.asp?main=task&id_task=72
// Сложность: 45%
//
// Примеры:
//   abdc → acbd
//   word → wrdo

#include <algorithm>
#include <iostream>
#include <string>

using namespace std;

int main() {
    string word;
    cin >> word;
    next_permutation(word.begin(), word.end());
    cout << word << '\n';
}
