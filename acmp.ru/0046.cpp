// acmp No 46 - Chislo E
#include <iostream>
#include <string>
using namespace std;

int main() {
    int n;
    cin >> n;
    const string e = "2.7182818284590452353602875";
    if (n == 0) {
        cout << "3";
    } else {
        cout << e.substr(0, n + 2);
    }
    return 0;
}