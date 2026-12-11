// acmp №206 · Домой на электричках
// https://acmp.ru/index.asp?main=task&id_task=206
// Сложность: 50%
//
// Примеры:
//   5 3 / 4 / 2 1 5 2 10 / 2 2 10 4 15 / 4 5 0 4 17 3 20 2 35 / 3 1 2 3 40 4 45 → 20

#include <functional>
#include <iostream>
#include <queue>
#include <utility>
#include <vector>

using namespace std;

struct Leg {
    int station, departure, arrival;
};

int main() {
    int stations, goal, trains;
    cin >> stations >> goal >> trains;
    vector<vector<Leg>> timetable(stations + 1);
    for (int i = 0; i < trains; ++i) {
        int stops, previous, departure;
        cin >> stops >> previous >> departure;
        for (int j = 1; j < stops; ++j) {
            int station, arrival;
            cin >> station >> arrival;
            timetable[previous].push_back({station, departure, arrival});
            previous = station;
            departure = arrival;
        }
    }

    constexpr int infinity = 1'000'000'001;
    vector<int> earliest(stations + 1, infinity);
    using Visit = pair<int, int>;
    priority_queue<Visit, vector<Visit>, greater<Visit>> pending;
    earliest[1] = 0;
    pending.emplace(0, 1);
    while (!pending.empty()) {
        auto [time, station] = pending.top();
        pending.pop();
        if (time != earliest[station]) {
            continue;
        }
        if (station == goal) {
            break;
        }
        for (const Leg& leg : timetable[station]) {
            if (time <= leg.departure && leg.arrival < earliest[leg.station]) {
                earliest[leg.station] = leg.arrival;
                pending.emplace(leg.arrival, leg.station);
            }
        }
    }
    cout << (earliest[goal] == infinity ? -1 : earliest[goal]) << '\n';
}
