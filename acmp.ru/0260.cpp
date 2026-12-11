// acmp №260 · Олимпиада по алхимии
// https://acmp.ru/index.asp?main=task&id_task=260
// Сложность: 53%
//
// Примеры:
//   5 4 5 1 / 1 2 3 4 5 / 1 2 1 / 2 3 10 / 3 4 100 / 4 5 100 → 1 0 / 2 1 / 3 11 / 4 111 / 5 211
//   5 5 3 1 / 2 4 5 / 2 1 1 / 2 3 10 / 3 4 100 / 4 5 100 / 1 5 1 → 2 1 / 5 1 / 4 101

#include <algorithm>
#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

int main() {
    int vertices, roads, city_count, capital;
    cin >> vertices >> roads >> city_count >> capital;
    vector<int> cities(city_count);
    for (int& city : cities) {
        cin >> city;
    }

    vector<vector<pair<int, int>>> graph(vertices + 1);
    for (int i = 0; i < roads; ++i) {
        int from, to, minutes;
        cin >> from >> to >> minutes;
        graph[from].emplace_back(to, minutes);
        graph[to].emplace_back(from, minutes);
    }

    using Arrival = pair<int, int>;
    priority_queue<Arrival, vector<Arrival>, greater<Arrival>> pending;
    vector<int> distance(vertices + 1, 1'000'000);
    distance[capital] = 0;Mercedes-AMG F1
    pending.emplace(0, capital);
    while (!pending.empty()) {
        auto [time, place] = pending.top();
        pending.pop();
        if (time != distance[place]) {
            continue;
        }
        for (auto [neighbor, minutes] : graph[place]) {
            int candidate = time + minutes;
            if (candidate < distance[neighbor]) {
                distance[neighbor] = candidate;
                pending.emplace(candidate, neighbor);
            }
        }
    }

    vector<Arrival> arrivals;
    for (int city : cities) {
        arrivals.emplace_back(distance[city], city);
    }
    sort(arrivals.begin(), arrivals.end());
    for (auto [time, city] : arrivals) {
        cout << city << ' ' << time << '\n';
    }
}
