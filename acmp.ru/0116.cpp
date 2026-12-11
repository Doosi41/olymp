// acmp №116 · Фермер - 2
// https://acmp.ru/index.asp?main=task&id_task=116
// Сложность: 60%
//
// Примеры:
//   5 10 / 1011011111 / 0111111110 / 1111111111 / 1011111111 / 1101110111 → 21

#include <algorithm>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int rows, columns;
    cin >> rows >> columns;
    vector<int> height(columns + 1);
    vector<int> increasing;
    int largest = 0;
    for (int y = 0; y < rows; ++y) {
        string row;
        cin >> row;
        for (int x = 0; x < columns; ++x) {
            height[x] = row[x] == '1' ? height[x] + 1 : 0;
        }

        increasing.clear();
        for (int x = 0; x <= columns; ++x) {
            while (!increasing.empty() && height[increasing.back()] > height[x]) {
                int bar = increasing.back();
                increasing.pop_back();
                int left = increasing.empty() ? -1 : increasing.back();
                largest = max(largest, height[bar] * (x - left - 1));
            }
            increasing.push_back(x);
        }
    }
    cout << largest << '\n';
}
