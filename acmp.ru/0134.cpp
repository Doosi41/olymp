// acmp №134 · Автобусы
// https://acmp.ru/index.asp?main=task&id_task=134
// Сложность: 50%
//
// Примеры:
//   3 / 1 3 / 4 / 1 0 2 5 / 1 1 2 3 / 2 3 3 5 / 1 1 3 10 → 5

#include <algorithm>
#include <iostream>
#include <queue>
#include <vector>

using namespace std;

struct Trip {
    int departure;
    int destination;
    int arrival;
};

int main() {
    int villages, start, goal, trip_count;
    cin >> villages >> start >> goal >> trip_count;

    vector<vector<Trip>> trips(villages + 1);
    for (int i = 0; i < trip_count; ++i) {
        int origin;
        Trip trip;
        cin >> origin >> trip.departure >> trip.destination >> trip.arrival;
        trips[origin].push_back(trip);
    }

    for (auto& outgoing : trips) {
        sort(outgoing.begin(), outgoing.end(), [](const Trip& a, const Trip& b) {
            return a.departure < b.departure;
        });
    }

    constexpr int unreachable = 10'001;
    vector<int> earliest(villages + 1, unreachable);
    queue<int> pending;
    earliest[start] = 0;
    pending.push(start);
    while (!pending.empty()) {
        int village = pending.front();
        pending.pop();
        auto& outgoing = trips[village];

        // Every reachable trip has a fixed arrival time and only needs processing once.
        while (!outgoing.empty() && outgoing.back().departure >= earliest[village]) {
            Trip trip = outgoing.back();
            outgoing.pop_back();
            if (trip.arrival < earliest[trip.destination]) {
                earliest[trip.destination] = trip.arrival;
                pending.push(trip.destination);
            }
        }
    }

    cout << (earliest[goal] == unreachable ? -1 : earliest[goal]) << '\n';
}
