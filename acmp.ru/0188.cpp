// acmp №188 · День рождения
// https://acmp.ru/index.asp?main=task&id_task=188
// Сложность: 65%
//
// Примеры:
//   1 → 0
//   2 → 1
//   5 → 44
//   20 → 895014631192902121

#include <algorithm>
#include <iostream>
#include <string>

using namespace std;

string next_count(const string& last, const string& previous, int multiplier) {
    string result;
    int carry = 0;
    for (size_t i = 0; i < max(last.size(), previous.size()) || carry > 0; ++i) {
        int a = i < last.size() ? last[i] - '0' : 0;
        int b = i < previous.size() ? previous[i] - '0' : 0;
        int digit = (a + b) * multiplier + carry;
        result += char('0' + digit % 10);
        carry = digit / 10;
    }
    return result;
}

int main() {
    int n;
    cin >> n;
    string previous = "1", last = "0";
    for (int size = 2; size <= n; ++size) {
        string current = next_count(last, previous, size - 1);
        previous.swap(last);
        last.swap(current);
    }
    reverse(last.begin(), last.end());
    cout << last << '\n';
}
