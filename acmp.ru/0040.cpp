// acmp No 40 - 2^N
#include <iostream>
#include <string>
using namespace std;

int main() {
    int n;
    cin >> n;

    string result = "1";
    for (int i = 0; i < n; ++i) {
        int carry = 0;
        for (int j = static_cast<int>(result.size()) - 1; j >= 0; --j) {
            int value = (result[j] - '0') * 2 + carry;
            result[j] = char('0' + value % 10);
            carry = value / 10;
        }
        if (carry) result.insert(result.begin(), char('0' + carry));
    }
    cout << result;
    return 0;
}
