// acmp №71 · Две кучки камней
// https://acmp.ru/index.asp?main=task&id_task=71
// Сложность: 43%
//
// Примеры:
//   5 / 5 8 13 27 14 → 3

#include <algorithm>
#include <cstdlib>
#include <iostream>
#include <vector>

using namespace std;

int minimum_difference(const vector<int>& weights, int index, int difference) {
    if (index == static_cast<int>(weights.size())) {
        return abs(difference);
    }

    return min(minimum_difference(weights, index + 1, difference + weights[index]),
               minimum_difference(weights, index + 1, difference - weights[index]));
}

int main() {
    int n;
    cin >> n;
    vector<int> weights(n);
    for (int& weight : weights) {
        cin >> weight;
    }

    // Swapping the piles preserves the result, so fix the first stone's pile.
    cout << minimum_difference(weights, 1, weights.front()) << '\n';
}
