// acmp No 43 - Nuli
#include <iostream>
#include <string>
using namespace std;

int main() {
    string bits;
    cin >> bits;

    int current = 0, answer = 0;
    for (char bit : bits) {
        if (bit == '0') {
            ++current;
            if (current > answer) answer = current;
        } else {
            current = 0;
        }
    }
    cout << answer;
    return 0;
}
