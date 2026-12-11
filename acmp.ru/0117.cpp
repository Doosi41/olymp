// acmp №117 · Опасная зона
// https://acmp.ru/index.asp?main=task&id_task=117
// Сложность: 57%
//
// Примеры:
//   10 / 4 6 / 2 5 / 6 4 / 7 7 / 4 4 / 1 5 / 3 8 / 3 2 / 5 7 / 7 3 → 26

#include <algorithm>
#include <iostream>
#include <utility>
#include <vector>

using namespace std;

using Point = pair<int, int>;

long long turn(Point a, Point b, Point c) {
    return 1LL * (b.first - a.first) * (c.second - a.second)
         - 1LL * (b.second - a.second) * (c.first - a.first);
}

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    cin >> n;
    vector<Point> points(n);
    for (auto& [x, y] : points) {
        cin >> x >> y;
    }
    sort(points.begin(), points.end());
    points.erase(unique(points.begin(), points.end()), points.end());

    vector<Point> hull;
    for (Point p : points) {
        while (hull.size() >= 2 && turn(hull[hull.size() - 2], hull.back(), p) <= 0) {
            hull.pop_back();
        }
        hull.push_back(p);
    }
    size_t lower_size = hull.size();
    for (int i = static_cast<int>(points.size()) - 2; i >= 0; --i) {
        Point p = points[i];
        while (hull.size() > lower_size && turn(hull[hull.size() - 2], hull.back(), p) <= 0) {
            hull.pop_back();
        }
        hull.push_back(p);
    }

    long long twice_area = 0;
    for (size_t i = 1; i < hull.size(); ++i) {
        twice_area += turn({0, 0}, hull[i - 1], hull[i]);
    }
    cout << (twice_area + 1) / 2 << '\n';
}
