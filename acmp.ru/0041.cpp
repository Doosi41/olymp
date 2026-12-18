// acmp No 41 - Sortirovka podschetom
#include <iostream>
#include <vector>
using namespace std;

int main() {
    int n;
    cin >> n;
    vector<int> count(201, 0);

    for (int i = 0; i < n; ++i) {
        int value;
        cin >> value;
        ++count[value + 100];
    }

    bool first = true;
    for (int i = 0; i < 201; ++i) {
        for (int j = 0; j < count[i]; ++j) {
            if (!first) cout << ' ';
            cout << i - 100;
            first = false;
        }
    }
    return 0;
}
