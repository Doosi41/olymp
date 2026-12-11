// acmp №223 · Анаграммер
// https://acmp.ru/index.asp?main=task&id_task=223
// Сложность: 75%
//
// Примеры:
//   TROT / TORT → 2
//   MADAM / ADAMM → 4
//   LONG / GONG → 0
//   AAAAAAAA / AAAAAAAA → 1430

#include <iostream>
#include <string>
#include <vector>

using namespace std;

using Count = __uint128_t;

void print_count(Count value) {
    if (value >= 10) {
        print_count(value / 10);
    }
    cout << static_cast<int>(value % 10);
}

int main() {
    string source, target;
    cin >> source >> target;
    int n = static_cast<int>(source.size());
    int width = n + 1;
    vector<Count> ways(width * width * width);
    auto count = [&](int length, int input, int output) -> Count& {
        return ways[(length * width + input) * width + output];
    };
    for (int input = 0; input <= n; ++input) {
        for (int output = 0; output <= n; ++output) {
            count(0, input, output) = 1;
        }
    }

    for (int length = 1; length <= n; ++length) {
        for (int input = 0; input + length <= n; ++input) {
            for (int output = 0; output + length <= n; ++output) {
                // 'inside' letters leave the stack before the first pushed letter.
                for (int inside = 0; inside < length; ++inside) {
                    if (source[input] == target[output + inside]) {
                        count(length, input, output) += count(inside, input + 1, output)
                            * count(length - inside - 1, input + inside + 1, output + inside + 1);
                    }
                }
            }
        }
    }
    print_count(count(n, 0, 0));
    cout << '\n';
}
