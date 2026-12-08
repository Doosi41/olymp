#include <algorithm>
#include <cmath>
#include <iostream>
#include <limits>
#include <random>
#include <utility>
#include <vector>

using namespace std;

struct Agent {
    int output, input_price, output_price;
    int first, last;
    vector<int> before, after;
};

struct Route {
    vector<int> order;
    long long cost = 0;
    double gain = 0, risk = 0;
};

class Solver {
    int n;
    long long initial_tokens, budget;
    double quality = 0;
    vector<Agent> agents;
    vector<vector<double>> gain, risk;
    vector<vector<int>> regret;
    vector<long long> initial_regret;
    long long cost_bound = 0;
    Route cheapest, best;
    mt19937 random{2026};

    double objective(const Route& route) const {
        double value = quality + route.gain;
        double quality_term = n == 1 ? 0 : log(max(value, 1e-12));
        return quality_term - static_cast<double>(route.cost) / budget - 0.002 * route.risk;
    }

    void keep(const Route& route) {
        if (cheapest.order.empty() || route.cost < cheapest.cost) {
            cheapest = route;
        }
        if (route.cost <= budget && (best.order.empty() || objective(route) > objective(best))) {
            best = route;
        }
    }

    vector<int> indegrees() const {
        vector<int> degree(n);
        for (int i = 0; i < n; ++i) {
            degree[i] = static_cast<int>(agents[i].before.size());
        }
        return degree;
    }

    void tighten_intervals() {
        vector<int> degree = indegrees();
        vector<int> topological;
        for (int i = 0; i < n; ++i) {
            if (degree[i] == 0) {
                topological.push_back(i);
            }
        }
        for (int k = 0; k < n; ++k) {
            int from = topological[k];
            for (int to : agents[from].after) {
                agents[to].first = max(agents[to].first, agents[from].first + 1);
                if (--degree[to] == 0) {
                    topological.push_back(to);
                }
            }
        }
        for (int k = n - 1; k >= 0; --k) {
            int from = topological[k];
            for (int to : agents[from].after) {
                agents[from].last = min(agents[from].last, agents[to].last - 1);
            }
        }
    }

    void initialize_cost_bound() {
        for (int i = 0; i < n; ++i) {
            const Agent& a = agents[i];
            cost_bound += initial_tokens * a.input_price + 1LL * a.output * a.output_price;
            for (int j = i + 1; j < n; ++j) {
                const Agent& b = agents[j];
                int forward = a.output * b.input_price;
                int backward = b.output * a.input_price;
                int minimum = min(forward, backward);
                if (a.last < b.first) {
                    minimum = forward;
                } else if (b.last < a.first) {
                    minimum = backward;
                }
                cost_bound += minimum;
                regret[i][j] = forward - minimum;
                regret[j][i] = backward - minimum;
                // The reverse order of a forced pair will never be selected.
                initial_regret[i] += regret[i][j];
                initial_regret[j] += regret[j][i];
            }
        }
    }

    Route construct(int attempt, bool enforce_bound) {
        vector<int> degree = indegrees(), deadlines(n);
        vector<long long> remaining_regret = initial_regret;
        for (const Agent& agent : agents) {
            ++deadlines[agent.last];
        }

        Route route;
        route.order.reserve(n);
        long long lower_bound = cost_bound;
        long long tokens = initial_tokens;
        double price_weight = attempt == 0 ? 1 : 0.6 + 0.20 * (attempt % 11);
        int mode = attempt % 6;
        for (int position = 0; position < n; ++position) {
            // A full prefix of the remaining slots must take one of its own jobs now.
            int required_deadline = position;
            int due = 0;
            for (; required_deadline < n; ++required_deadline) {
                due += deadlines[required_deadline];
                if (due == required_deadline - position + 1) {
                    break;
                }
            }

            int previous = route.order.empty() ? -1 : route.order.back();
            int chosen = -1;
            double best_priority = numeric_limits<double>::infinity();
            for (int i = 0; i < n; ++i) {
                const Agent& a = agents[i];
                if (degree[i] != 0 || a.first > position || a.last > required_deadline) {
                    continue;
                }

                long long penalty = remaining_regret[i];
                if (enforce_bound && lower_bound + penalty > budget) {
                    continue;
                }
                double priority = price_weight * penalty / budget;
                if (mode == 1) {
                    priority += 0.03 * (a.last - position) / n;
                } else if (mode == 2) {
                    priority += 0.04 * a.output / (5.0 * a.input_price + a.output + 1.0);
                } else if (mode == 3 && previous >= 0) {
                    priority -= 0.04 * (gain[previous][i] / 100 - 0.4 * risk[previous][i]);
                }
                if (attempt >= 6) {
                    double noise = (random() % 65536) / 65536.0;
                    priority += noise * (attempt % 3 + 1) * 0.008 / sqrt(n);
                }
                if (priority < best_priority) {
                    best_priority = priority;
                    chosen = i;
                }
            }
            if (chosen == -1) {
                return {};
            }

            const Agent& a = agents[chosen];
            route.order.push_back(chosen);
            route.cost += tokens * a.input_price + 1LL * a.output * a.output_price;
            tokens += a.output;
            if (previous >= 0) {
                route.gain += gain[previous][chosen];
                route.risk += risk[previous][chosen];
            }
            lower_bound += remaining_regret[chosen];
            degree[chosen] = -1;
            --deadlines[a.last];
            for (int next : a.after) {
                --degree[next];
            }
            for (int i = 0; i < n; ++i) {
                remaining_regret[i] -= regret[i][chosen];
            }
        }
        return route;
    }

    bool fits(int id, int position, const vector<int>& positions) const {
        const Agent& a = agents[id];
        if (position < a.first || position > a.last) {
            return false;
        }
        for (int predecessor : a.before) {
            if (positions[predecessor] >= position) {
                return false;
            }
        }
        for (int successor : a.after) {
            if (positions[successor] <= position) {
                return false;
            }
        }
        return true;
    }

    void improve(Route route, int rounds, bool reduce_cost) {
        vector<int> positions(n);
        vector<long long> outputs(n + 1), prices(n + 1);
        auto index_route = [&] {
            for (int i = 0; i < n; ++i) {
                int id = route.order[i];
                positions[id] = i;
                outputs[i + 1] = outputs[i] + agents[id].output;
                prices[i + 1] = prices[i] + agents[id].input_price;
            }
        };
        index_route();
        double value = objective(route);
        for (int step = 0; step < rounds; ++step) {
            int left = random() % (n - 1);
            int span = (step % 3 == 0) ? n - 1 - left : min(n - 1 - left, 12);
            int right = left + 1 + random() % span;
            int x = route.order[left], y = route.order[right];
            if (!fits(x, right, positions) || !fits(y, left, positions)) {
                continue;
            }

            const Agent& a = agents[x];
            const Agent& b = agents[y];
            long long middle_outputs = outputs[right] - outputs[left + 1];
            long long middle_prices = prices[right] - prices[left + 1];
            long long delta_cost = (b.output - a.output) * middle_prices
                                 + (a.input_price - b.input_price) * middle_outputs
                                 + 1LL * b.output * a.input_price
                                 - 1LL * a.output * b.input_price;
            long long new_cost = route.cost + delta_cost;
            if (!reduce_cost && new_cost > budget) {
                continue;
            }

            double new_gain = route.gain, new_risk = route.risk;
            int affected[] = {left - 1, left, right - 1, right};
            auto swapped = [&](int position) {
                if (position == left) {
                    return y;
                }
                return position == right ? x : route.order[position];
            };
            for (int k = 0; k < 4; ++k) {
                int i = affected[k];
                if (i < 0 || i + 1 >= n || (k > 0 && i == affected[k - 1])) {
                    continue;
                }
                int from = route.order[i], to = route.order[i + 1];
                new_gain += gain[swapped(i)][swapped(i + 1)] - gain[from][to];
                new_risk += risk[swapped(i)][swapped(i + 1)] - risk[from][to];
            }

            Route candidate;
            candidate.cost = new_cost;
            candidate.gain = new_gain;
            candidate.risk = new_risk;
            double next_value = objective(candidate);
            double change = reduce_cost ? -static_cast<double>(delta_cost) / budget
                                        : next_value - value;
            double cooling = 1.0 - static_cast<double>(step) / rounds;
            double temperature = (reduce_cost ? 0.08 : 1.5) * cooling * cooling / n;
            if (change < 0 && (random() / (1.0 + mt19937::max())) >= exp(change / temperature)) {
                continue;
            }

            swap(route.order[left], route.order[right]);
            route.cost = new_cost;
            route.gain = new_gain;
            route.risk = new_risk;
            value = next_value;
            keep(route);
            index_route();
            if (reduce_cost && new_cost <= budget) {
                break;
            }
        }
    }

    void exact(Route& route, vector<int>& degree, long long tokens,
               int& nodes_left, bool stop_after_feasible) {
        if (nodes_left == 0) {
            return;
        }
        --nodes_left;
        int position = static_cast<int>(route.order.size());
        if (position == n) {
            keep(route);
            return;
        }
        int previous = position == 0 ? -1 : route.order.back();
        for (int i = 0; i < n; ++i) {
            const Agent& a = agents[i];
            if (degree[i] != 0 || a.first > position || a.last < position) {
                continue;
            }
            long long cost = tokens * a.input_price + 1LL * a.output * a.output_price;
            if (route.cost + cost > budget) {
                continue;
            }

            double old_gain = route.gain, old_risk = route.risk;
            if (previous >= 0) {
                route.gain += gain[previous][i];
                route.risk += risk[previous][i];
            }
            route.order.push_back(i);
            route.cost += cost;
            degree[i] = -1;
            for (int next : a.after) {
                --degree[next];
            }
            exact(route, degree, tokens + a.output, nodes_left, stop_after_feasible);
            for (int next : a.after) {
                ++degree[next];
            }
            degree[i] = 0;
            route.cost -= cost;
            route.order.pop_back();
            route.gain = old_gain;
            route.risk = old_risk;
            if (nodes_left == 0 || (stop_after_feasible && !best.order.empty())) {
                return;
            }
        }
    }

public:
    Solver(int count, long long tokens, long long limit)
        : n(count), initial_tokens(tokens), budget(limit), agents(n),
          gain(n, vector<double>(n)), risk(n, vector<double>(n)),
          regret(n, vector<int>(n)), initial_regret(n) {}

    void read(istream& input) {
        for (Agent& agent : agents) {
            double capability;
            input >> capability >> agent.output >> agent.input_price >> agent.output_price;
            quality += capability;
        }
        for (auto& row : gain) {
            for (double& value : row) {
                input >> value;
            }
        }
        for (auto& row : risk) {
            for (double& value : row) {
                input >> value;
            }
        }

        int edges;
        input >> edges;
        for (int i = 0; i < edges; ++i) {
            int from, to;
            input >> from >> to;
            --from;
            --to;
            agents[from].after.push_back(to);
            agents[to].before.push_back(from);
        }
        for (Agent& agent : agents) {
            input >> agent.first >> agent.last;
            --agent.first;
            --agent.last;
        }
    }

    vector<int> solve() {
        tighten_intervals();
        if (n <= 9) {
            Route route;
            vector<int> degree = indegrees();
            int nodes_left = 1'000'000;
            exact(route, degree, initial_tokens, nodes_left, false);
            return best.order;
        }

        initialize_cost_bound();
        vector<Route> starts;
        for (int attempt = 0; attempt < 64; ++attempt) {
            Route route = construct(attempt, attempt % 4 != 0);
            if (!route.order.empty()) {
                keep(route);
                starts.push_back(std::move(route));
            }
        }

        if (best.order.empty()) {
            sort(starts.begin(), starts.end(), [](const Route& a, const Route& b) {
                return a.cost < b.cost;
            });
            for (int i = 0; i < 16 && best.order.empty() && !starts.empty(); ++i) {
                improve(i % 2 == 0 ? cheapest : starts[i % starts.size()], 18000, true);
            }
            if (best.order.empty() && n <= 24) {
                Route route;
                vector<int> degree = indegrees();
                int nodes_left = 1'000'000;
                exact(route, degree, initial_tokens, nodes_left, true);
            }
        }

        if (!best.order.empty()) {
            for (int i = 0; i < 10; ++i) {
                improve(best, 16000, false);
            }
            return best.order;
        }
        return cheapest.order;
    }
};

int main() {
    ios::sync_with_stdio(false);
    cin.tie(nullptr);

    int n;
    long long initial_tokens, budget;
    if (!(cin >> n >> initial_tokens >> budget)) {
        return 0;
    }
    Solver solver(n, initial_tokens, budget);
    solver.read(cin);
    vector<int> order = solver.solve();
    for (int i = 0; i < static_cast<int>(order.size()); ++i) {
        if (i > 0) {
            cout << ' ';
        }
        cout << order[i] + 1;
    }
    cout << '\n';
}
