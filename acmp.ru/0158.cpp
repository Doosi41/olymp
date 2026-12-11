// acmp №158 · Великий комбинатор
// https://acmp.ru/index.asp?main=task&id_task=158
// Сложность: 60%
//
// Примеры:
//   15 2 → 10

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

string add(const string& a, const string& b) {
    string sum;
    int carry = 0;
    for (size_t i = 0; i < max(a.size(), b.size()) || carry != 0; ++i) {
        if (i < a.size()) {
            carry += a[i] - '0';
        }
        if (i < b.size()) {
            carry += b[i] - '0';
        }
        sum += char('0' + carry % 10);
        carry /= 10;
    }
    return sum;
}

int main() {
    int rubles, partners;
    cin >> rubles >> partners;
    int bills = rubles / 5;
    // One way to distribute any number of bills to the first person.
    vector<string> ways(bills + 1, "1");
    for (int person = 0; person < partners; ++person) {
        for (int amount = 1; amount <= bills; ++amount) {
            ways[amount] = add(ways[amount], ways[amount - 1]);
        }
    }
    reverse(ways.back().begin(), ways.back().end());
    cout << ways.back() << '\n';
}
