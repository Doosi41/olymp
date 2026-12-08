// acmp №209 · Целые точки
// https://acmp.ru/index.asp?main=task&id_task=209
// Сложность: 64%
//
// Примеры:
//   4 / -1 -1 / -1 1 / 1 1 / 1 -1 → 1
//   3 / 0 0 / 0 2 / 2 0 → 0

#include <cstdlib>
#include <iostream>
#include <numeric>
#include <vector>

using namespace std;

struct Point {
    long long x, y;
};

int main() {
    int n;
    cin >> n;
    vector<Point> vertices(n);
    for (Point& point : vertices) {
        cin >> point.x >> point.y;
    }

    long long twice_area = 0;
    long long boundary = 0;
    for (int i = 0; i < n; ++i) {
        const Point& from = vertices[i];
        const Point& to = vertices[(i + 1) % n];
        twice_area += from.x * to.y - from.y * to.x;
        boundary += gcd(to.x - from.x, to.y - from.y);
    }

    // Pick's theorem: twice the area equals 2 * interior + boundary - 2.
    cout << (abs(twice_area) - boundary + 2) / 2 << '\n';
}
