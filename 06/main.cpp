#include <iostream>
#include <algorithm>
#include <assert.h>
#include <map>
#include <numeric>
#include <ranges>
#include <set>
#include <sstream>
#include <vector>
#include <cmath>
#include <queue>

using namespace std;

using adjacency_list_t = map<int, set<int>>;

int to_int(auto split_element) {
    int n;
    const string_view sv(split_element);
    from_chars(sv.begin(), sv.end(), n);

    return n;
}

map<int, int> dfs_sp(const adjacency_list_t& adjacency_list, int start_node) {
    set<int> explored;
    queue<pair<int, int>> to_explore;
    auto paths = adjacency_list | views::transform([](const auto& p) { return make_pair(p.first, -1); }) | ranges::to<map<int, int>>();
    to_explore.emplace(start_node, 0);
    explored.insert(start_node);
    while (!to_explore.empty()) {
        auto [node, length] = to_explore.front();
        to_explore.pop();
        paths[node] = length;
        for (const auto& neighbour : adjacency_list.at(node)) {
            if (!explored.contains(neighbour)) {
                explored.insert(neighbour);
                to_explore.emplace(neighbour, length + 1);
            }
        }
    }
    return paths;
}

int main() {
    cerr << "Parsing..." << endl;
    adjacency_list_t adjacency_list;
    string s;
    while (getline(cin, s)) {
        auto split_v = s | views::split('-');
        auto split_v_it = split_v.begin();
        int node_from = to_int(*split_v_it);
        for (int node_to : *(++split_v_it) |
                views::split(',') |
                views::transform([&](auto p_part) { return to_int(p_part); })) {
            if (!adjacency_list.contains(node_from)) adjacency_list[node_from] = {};
            adjacency_list[node_from].insert(node_to);
            if (!adjacency_list.contains(node_to)) adjacency_list[node_to] = {};
            adjacency_list[node_to].insert(node_from);
                }
    }

    cerr << "Number of elements: " << adjacency_list.size() << endl;
    cerr << "Side: " << std::sqrt(adjacency_list.size()) << endl;
    cerr << "Number of corners: " << ranges::distance(adjacency_list | views::filter([](const auto& p) { return p.second.size() == 2; })) << endl;
    cerr << "Number of side / 4: " << ranges::distance(adjacency_list | views::filter([](const auto& p) { return p.second.size() == 3; })) / 4 << endl;

    auto corners = adjacency_list |
        views::filter([](const auto& p) { return p.second.size() == 2; }) |
        views::transform([&](const auto& p) { return dfs_sp(adjacency_list, p.first); }) |
        ranges::to<vector>();

    for (const auto& p : corners[0]) {
        if (corners[1].at(p.first) == p.second &&
            corners[2].at(p.first) == p.second &&
            corners[3].at(p.first) == p.second) {
            cerr << p.first << " (degree=" << adjacency_list[p.first].size() << ")" << endl;
        }
    }

    // cerr << "DFSing..." << endl;
    // int min_max_path = numeric_limits<int>::max();
    // int center_node = -1;
    // for (auto p : adjacency_list) {
    //     if (p.first != 1016) continue;
    //
    //     map<int, int> paths;
    //
    //     if (p.second.size() != 4) continue;
    //     set<int> explored;
    //     vector to_explore{ make_pair(p.first, 0) };
    //     int max_path = 0;
    //     while (!to_explore.empty()) {
    //         auto [node_from, path_length] = to_explore.back();
    //         paths[node_from] = path_length;
    //         if (p.first == 1016 && path_length == 573) {
    //             cerr << node_from << endl;
    //         }
    //         if (path_length > max_path) {
    //             max_path = path_length;
    //         }
    //         to_explore.pop_back();
    //         explored.insert(node_from);
    //         for (auto node_to : adjacency_list[node_from]) {
    //             if (explored.contains(node_to)) continue;
    //             to_explore.emplace_back(node_to, path_length + 1);
    //         }
    //     }
    //     // cerr << p.first << " - " << max_path << endl;
    //     if (max_path < min_max_path) {
    //         min_max_path = max_path;
    //         center_node = p.first;
    //     }
    //
    //     // map<int, int> count_by_len;
    //     // for (const auto& p : paths) {
    //     //     count_by_len[p.second] = count_by_len.contains(p.second) ? count_by_len[p.second] + 1 : 1;
    //     // }
    //     // for (const auto& pp : count_by_len) {
    //     //     cerr << pp.first << " - " << pp.second << endl;
    //     // }
    // }
    //
    //
    //
    // cout << center_node << endl;

    return 0;
}
