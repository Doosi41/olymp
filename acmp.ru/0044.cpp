// acmp No 44 - Strelki
#include <iostream>
#include <string>
using namespace std;

int main() {
    string s;
    cin >> s;

    int answer = 0;
    for (int i = 0; i + 4 < static_cast<int>(s.size()); ++i) {
        if (s.substr(i, 5) == ">>-->" ||
            s.substr(i, 5) == "<--<<") {
            ++answer;
        }
    }
    cout << answer;
    return 0;
}
