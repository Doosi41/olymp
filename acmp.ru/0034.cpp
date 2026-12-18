// acmp No 34 - Sekretnoe soobschenie
#include <iostream>
#include <string>
#include <vector>
using namespace std;

int main() {
    int n, k;
    string secret;
    cin >> n >> k >> secret;

    vector<int> frequency(100000, 0);
    for (int i = 0; i + k <= n; ++i) {
        int number = 0;
        for (int j = i; j < i + k; ++j) {
            number = number * 10 + (secret[j] - '0');
        }
        if (++frequency[number] >= 2) {
            cout << "YES";
            return 0;
        }
    }
    cout << "NO";
    return 0;
}
