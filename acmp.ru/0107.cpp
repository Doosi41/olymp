// acmp №107 · Красивые номера
// https://acmp.ru/index.asp?main=task&id_task=107
// Сложность: 52%
//
// Примеры:
//   8727333 → 8727-333 / 5
//   8827291 → 88-272-91 / 4

#include <iostream>
#include <string>
#include <vector>

using namespace std;

int beauty(const string& group) {
    string pattern;
    char next = 'a';
    char label[10]{};
    for (char digit : group) {
        char& assigned = label[digit - '0'];
        if (assigned == 0) {
            assigned = next++;
        }
        pattern += assigned;
    }

    if (pattern == "aaaa") {
        return 5;
    }
    if (pattern == "abba") {
        return 4;
    }
    if (pattern == "aaa" || pattern == "abab" || pattern == "aabb"
            || pattern == "abbb" || pattern == "abaa" || pattern == "aaba"
            || pattern == "aaab") {
        return 3;
    }
    if (pattern == "aa" || pattern == "aba" || pattern == "aab"
            || pattern == "abb" || pattern == "abac" || pattern == "abcb") {
        return 2;
    }
    return 0;
}

int main() {
    string number;
    cin >> number;
    const vector<vector<int>> partitions{{4, 3}, {3, 4}, {2, 3, 2},
                                         {3, 2, 2}, {2, 2, 3}};
    int best = -1;
    string answer;
    for (const auto& lengths : partitions) {
        string formatted;
        int offset = 0, score = 0;
        for (int length : lengths) {
            if (offset > 0) {
                formatted += '-';
            }
            string group = number.substr(offset, length);
            formatted += group;
            score += beauty(group);
            offset += length;
        }
        if (score > best) {
            best = score;
            answer = formatted;
        }
    }
    cout << answer << '\n' << best << '\n';
}
