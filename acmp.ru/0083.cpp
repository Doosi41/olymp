// acmp №83 · Симпатичные узоры
// https://acmp.ru/index.asp?main=task&id_task=83
// Сложность: 66%
//
// Примеры:
//   2 2 → 14
//   3 3 → 322

#include <algorithm>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    int height, width;
    cin >> height >> width;
    if (height < width) {
        swap(height, width);
    }

    int masks = 1 << width;
    int full_row = masks - 1;
    vector<vector<int>> compatible(masks);
    for (int previous = 0; previous < masks; ++previous) {
        for (int current = 0; current < masks; ++current) {
            int black = previous & current;
            int white = full_row ^ (previous | current);
            if (!(black & (black >> 1)) && !(white & (white >> 1))) {
                compatible[previous].push_back(current);
            }
        }
    }

    vector<long long> ways(masks, 1);
    for (int row = 1; row < height; ++row) {
        vector<long long> next(masks, 0);
        for (int previous = 0; previous < masks; ++previous) {
            for (int current : compatible[previous]) {
                next[current] += ways[previous];
            }
        }
        ways.swap(next);
    }

    long long total = 0;
    for (long long count : ways) {
        total += count;
    }
    cout << total << '\n';
}
