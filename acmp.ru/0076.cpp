// acmp №76 · Музей
// https://acmp.ru/index.asp?main=task&id_task=76
// Сложность: 50%
//
// Примеры:
//   6 / 09:00 10:07 / 10:20 11:35 / 12:00 17:00 / 11:00 11:30 / 11:20 12:30 / 11:30 18:15 → 4

#include <algorithm>
#include <array>
#include <iostream>

using namespace std;

int read_minute() {
    int hour, minute;
    char colon;
    cin >> hour >> colon >> minute;
    return hour * 60 + minute;
}

int main() {
    constexpr int minutes_per_day = 24 * 60;
    array<int, minutes_per_day + 1> change{};

    int visitors;
    cin >> visitors;
    for (int i = 0; i < visitors; ++i) {
        int arrival = read_minute();
        int departure = read_minute();
        ++change[arrival];
        // Visitors arriving and leaving in the same minute overlap.
        --change[departure + 1];
    }

    int present = 0;
    int maximum = 0;
    for (int delta : change) {
        present += delta;
        maximum = max(maximum, present);
    }
    cout << maximum << '\n';
}
