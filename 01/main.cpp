#include <algorithm>
#include <iostream>
#include <map>
#include <ranges>
#include <vector>

using namespace std;

typedef map<int, size_t> num_map;

int main() {
    // Read input
    vector<int> nums;
    int i;
    while (cin >> i) nums.push_back(i);

    // Count occurrences
    num_map n_map = ranges::fold_left(nums, num_map{}, [](num_map &&m, int n) {
        m[n] = m.contains(n) ? m[n] + 1 : 1;
        return std::move(m);
    });

    vector<pair<int, size_t>> vals;
    vals.reserve(n_map.size());
    while (!n_map.empty()) {
        auto nh = n_map.extract(n_map.begin());
        vals.emplace_back(nh.key(), nh.mapped());
    }
    ranges::sort(vals, [](const num_map::value_type &a, const num_map::value_type &b) {
        return a.second > b.second;
    });

    cout << vals[0].first * vals[1].first * vals[2].first << endl;

    size_t x = 1;
    for (int i = 0; i < 3; ++i) {
        x *= vals.back().first;
        vals.pop_back();
    }
    cout << x << endl;

    return 0;
}
