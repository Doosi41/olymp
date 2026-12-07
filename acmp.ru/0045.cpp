// acmp №45 · Произведение цифр
// https://acmp.ru/index.asp?main=task&id_task=45
// Сложность: 42%
//
// Примеры:
//   10 → 25
//   13 → -1
//   8 → 8
//   90 → 259

#include <algorithm>
#include <iostream>
#include <string>

using namespace std;

int main() {
    int product;
    cin >> product;
    if (product < 2) {
        cout << (product == 0 ? 10 : 1) << '\n';
        return 0;
    }

    string digits;
    for (int digit = 9; digit >= 2; --digit) {
        while (product % digit == 0) {
            digits += static_cast<char>('0' + digit);
            product /= digit;
        }
    }

    reverse(digits.begin(), digits.end());
    cout << (product == 1 ? digits : "-1") << '\n';
}
