// acmp №146 · Длинный корень
// https://acmp.ru/index.asp?main=task&id_task=146
// Сложность: 67%
//
// Примеры:
//   17 → 4

#include <iostream>
#include <string>

using namespace std;

void normalize(string& number) {
    size_t first_digit = number.find_first_not_of('0');
    if (first_digit == string::npos) {
        number = "0";
    } else {
        number.erase(0, first_digit);
    }
}

string multiply_and_add(string number, int multiplier, int carry) {
    for (size_t i = number.size(); i > 0; --i) {
        int value = (number[i - 1] - '0') * multiplier + carry;
        number[i - 1] = static_cast<char>('0' + value % 10);
        carry = value / 10;
    }
    if (carry > 0) {
        number = to_string(carry) + number;
    }
    normalize(number);
    return number;
}

bool less_or_equal(const string& left, const string& right) {
    if (left.size() != right.size()) {
        return left.size() < right.size();
    }
    return left <= right;
}

void subtract(string& number, const string& other) {
    int borrow = 0;
    for (size_t offset = 0; offset < number.size(); ++offset) {
        size_t index = number.size() - 1 - offset;
        int digit = number[index] - '0' - borrow;
        if (offset < other.size()) {
            digit -= other[other.size() - 1 - offset] - '0';
        }
        borrow = digit < 0;
        number[index] = static_cast<char>('0' + digit + 10 * borrow);
    }
    normalize(number);
}

int main() {
    string input;
    cin >> input;
    if (input.size() % 2 == 1) {
        input.insert(input.begin(), '0');
    }

    string root = "0";
    string remainder = "0";
    for (size_t i = 0; i < input.size(); i += 2) {
        remainder.append(input, i, 2);
        normalize(remainder);

        // Adding digit d to the root increases (10 * root)^2 by d * (20 * root + d).
        int digit = 9;
        while (true) {
            string base = multiply_and_add(root, 20, digit);
            string increment = multiply_and_add(base, digit, 0);
            if (less_or_equal(increment, remainder)) {
                subtract(remainder, increment);
                break;
            }
            --digit;
        }

        root += static_cast<char>('0' + digit);
        normalize(root);
    }

    cout << root << '\n';
}
