#include <algorithm>
#include <array>
#include <iostream>
#include <limits>
#include <utility>
#include <vector>

using Int = long long;
// H and the shifted coordinate Q + limit both lie in [0, limit].
constexpr Int limit = std::numeric_limits<Int>::max() / 3 + 1;

// A valid input x >= need becomes min(x + add, cap).
struct Map {
    Int need = 0, add = 0, cap = limit;
};

struct Segment {
    // Indexed by entering residue and output coordinate (H or Q).
    Map map[3][2];
    bool valid[3] = {true, true, true};
    int sumMod = 0;
    int flip = 0;
};

// The possible leftovers are r + 3k for L <= k <= H.
// Clearing t on the left spends 2t - 3j on the right, 0 <= j <= floor(t/2).
// As t increases by 3 these progressions overlap or touch at distance 3.
// After clipping to the available value, the endpoints therefore suffice.
// Store H and Q = -ceil((L + r) / 2). Each step swaps the coordinates.
Segment single(long long value) {
    Segment s;
    s.sumMod = static_cast<int>(value % 3);
    s.flip = 1;
    for (int r = 0; r < 3; ++r) {
        int next = (r + s.sumMod) % 3;
        Int b = value / 3 + (r + s.sumMod) / 3;
        s.map[r][0] = {limit - b, b - limit, limit}; // H' = Q + b must be nonnegative.
        s.map[r][1] = {0, limit - (b - r + next + 1) / 2, limit - (next + 1) / 2};
    }
    return s;
}

Segment join(const Segment& left, const Segment& right) {
    Segment out;
    out.sumMod = (left.sumMod + right.sumMod) % 3;
    out.flip = left.flip ^ right.flip;
    for (int r = 0; r < 3; ++r) {
        int mid = (r + left.sumMod) % 3;
        out.valid[r] = left.valid[r] && right.valid[mid];
        if (!out.valid[r]) continue;
        for (int j = 0; j < 2; ++j) {
            const Map& a = left.map[r][j ^ right.flip];
            const Map& b = right.map[mid][j];
            Int need = std::max(a.need, b.need - a.add);
            if (a.cap < b.need || need > limit) {
                out.valid[r] = false;
                break;
            }
            Int cap = std::min(a.cap + b.add, b.cap);
            // Once the map is constant on its domain, discard excess shift.
            Int add = std::min(a.add + b.add, cap - need);
            out.map[r][j] = {need, add, cap};
        }
    }
    return out;
}

struct State {
    std::array<Int, 2> bounds = {0, limit};
    int r = 0;
    bool apply(const Segment& s) {
        if (!s.valid[r]) return false;
        auto prev = bounds;
        for (int j = 0; j < 2; ++j) {
            Int x = prev[j ^ s.flip];
            const Map& m = s.map[r][j];
            if (x < m.need) return false;
            bounds[j] = std::min(x + m.add, m.cap);
        }
        r = (r + s.sumMod) % 3;
        return true;
    }
};

class RangeTree {
    static constexpr int block = 8;
    std::vector<long long> values;
    int base = 1;
    std::vector<Segment> tree;

    void rebuild(int b) {
        int end = std::min<int>(values.size(), (b + 1) * block);
        Segment s;
        for (int i = b * block; i < end; ++i) s = join(s, single(values[i]));
        tree[base + b] = s;
    }

public:
    explicit RangeTree(std::vector<long long> input) : values(std::move(input)) {
        int count = (int(values.size()) + block - 1) / block;
        while (base < count) base *= 2;
        tree.resize(2 * base);
        for (int b = 0; b < count; ++b) rebuild(b);
        for (int p = base - 1; p > 0; --p) tree[p] = join(tree[2*p], tree[2*p+1]);
    }

    void update(int i, long long x) {
        values[i] = x;
        int b = i / block;
        rebuild(b);
        for (int p = (base + b) / 2; p > 0; p /= 2)
            tree[p] = join(tree[2*p], tree[2*p+1]);
    }

    bool beautiful(int l, int r) const { // half-open
        State state;
        while (l < r && l % block)
            if (!state.apply(single(values[l++]))) return false;

        int a = base + l / block, b = base + r / block;
        std::array<int, 32> deferred;
        int count = 0;
        while (a < b) {
            if (a % 2 && !state.apply(tree[a++])) return false;
            if (b % 2) deferred[count++] = --b;
            a /= 2;
            b /= 2;
        }
        while (count)
            if (!state.apply(tree[deferred[--count]])) return false;
        for (int i = std::max(l, r - r % block); i < r; ++i)
            if (!state.apply(single(values[i]))) return false;
        return state.r == 0 && state.bounds[1] == limit;
    }
};

int main() {
    std::ios::sync_with_stdio(false);
    std::cin.tie(nullptr);
    int n, q;
    std::cin >> n >> q;
    std::vector<long long> values(n);
    for (auto& v : values) std::cin >> v;
    RangeTree tree(std::move(values));
    while (q--) {
        int type, i;
        long long x;
        std::cin >> type >> i >> x;
        if (type == 1) tree.update(i - 1, x);
        else std::cout << (tree.beautiful(i - 1, int(x)) ? "YES\n" : "NO\n");
    }
}
