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

pair<set<int>, set<int>> dfs_color2(const adjacency_list_t& adjacency_list, int start_node) {
    const int color_no = 0;
    const int color_red = 1;
    const int color_white = 2;

    set<int> white_nodes, red_nodes;

    set<int> explored;
    queue<tuple<int, int, int>> to_explore;
    auto paths = adjacency_list | views::transform([](const auto& p) { return make_pair(p.first, -1); }) | ranges::to<map<int, int>>();
    to_explore.emplace(start_node, 0, color_no);
    explored.insert(start_node);
    int color_to_assign = 2;
    while (!to_explore.empty()) {
        auto [node, length, color] = to_explore.front();
        to_explore.pop();
        paths[node] = length;
        if (length == 0 || color == color_red) red_nodes.insert(node);
        if (length == 0 || color == color_white) white_nodes.insert(node);
        for (const auto& neighbour : adjacency_list.at(node)) {
            if (!explored.contains(neighbour)) {
                explored.insert(neighbour);

                int set_color = color;
                if (adjacency_list.at(neighbour).size() > 3 || (adjacency_list.at(node).size() == 2 && length != 0)) set_color = color_no;
                if (length == 0) set_color = color_to_assign--;
                to_explore.emplace(neighbour, length + 1, set_color);
            }
        }
    }

    return make_pair(white_nodes, red_nodes);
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
        views::transform([&](const auto& p) { return p.first; }) |
        ranges::to<vector>();
    auto corners_paths = corners |
        views::transform([&](const auto& c) { return dfs_sp(adjacency_list, c); }) |
        ranges::to<vector>();

    for (const auto& p : corners_paths[0]) {
        if (corners_paths[1].at(p.first) == p.second &&
            corners_paths[2].at(p.first) == p.second &&
            corners_paths[3].at(p.first) == p.second) {
            cerr << p.first << " (degree=" << adjacency_list[p.first].size() << ")" << endl;
        }
    }

    // int x_corner = 0;
    // int y_corner = corners_paths[0][corners[1]] > corners_paths[0][corners[2]] ? 2 : 1;
    // cerr << "Corner x to y: " << corners_paths[x_corner][corners[y_corner]] << endl;

    map<int, pair<int, int>> mapped = {
        // Demo
        // {1, make_pair(11, 20)},
        // {2, make_pair(10, 22)},
        // {3, make_pair(12, 20)}
        // Input
        {1, make_pair(47,30)},
        {2, make_pair(29,59)},
        {3, make_pair(56,35)}
    };

    // Pick a corner
    int corner = 0;

    // Color its continuous 2-degree connections red and white
    auto color2 = dfs_color2(adjacency_list, corners[corner]);

    // int start_node = 7; // Demo
    int start_node = 2026; // Input

    // Find dfs for 1, 2 and 3
    map<int, map<int, int>> paths {
        {1, dfs_sp(adjacency_list, 1)},
        {2, dfs_sp(adjacency_list, 2)},
        {3, dfs_sp(adjacency_list, 3)},
        {start_node, dfs_sp(adjacency_list, start_node)},
    };

    // Find their real coordinates with the shortest distance to red and white 2-degree nodes
    map<int, array<int, 2>> coords {
        {1, {numeric_limits<int>::max(), numeric_limits<int>::max()}},
        {2, {numeric_limits<int>::max(), numeric_limits<int>::max()}},
        {3, {numeric_limits<int>::max(), numeric_limits<int>::max()}},
        {start_node, {numeric_limits<int>::max(), numeric_limits<int>::max()}},
    };
    for (const auto& p : paths) {
        for (const auto& pp : p.second) {
            if (color2.first.contains(pp.first)) {
                // cerr << p.first << " coordinate red by " << pp.first << ": " << pp.second << endl;
                coords[p.first][0] = min(coords[p.first][0], pp.second);
            }
            if (color2.second.contains(pp.first)) {
                // cerr << p.first << " coordinate white by " << pp.first << ": " << pp.second << endl;
                coords[p.first][1] = min(coords[p.first][1], pp.second);
            }
        }
        cerr << p.first << " final red = " << coords[p.first][0] << "' white = '" << coords[p.first][1] << endl;
    }

    // Compare to their mapped distances

    bool found = false;
    int multiplier_for_real = 1;
    int multiplier_for_mapped = 1;
    for (int i = 1; i < 4; ++i) {
        for (int j = i + 1; j < 4; ++j) {
            int mapped_distance_x = abs(mapped.at(i).first - mapped.at(j).first);
            int mapped_distance_y = abs(mapped.at(i).second - mapped.at(j).second);
            if (mapped_distance_x == mapped_distance_y) continue;

            int real_distance_x = abs(coords[i][0] - coords[j][0]);
            int real_distance_y = abs(coords[i][1] - coords[j][1]);

            if ((mapped_distance_x > mapped_distance_y) != (real_distance_x > real_distance_y)) {
                // Turn!
                for (int k : { 1, 2, 3, start_node }) {
                    swap(coords[k][0], coords[k][1]);
                }
                swap(real_distance_x, real_distance_y);
            }

            if (real_distance_x > mapped_distance_y) {
                multiplier_for_mapped = mapped_distance_x != 0 ? real_distance_x / mapped_distance_x : real_distance_y / mapped_distance_y;
            } else {
                multiplier_for_real = real_distance_x != 0 ? mapped_distance_x / real_distance_x : mapped_distance_y / real_distance_y;
            }
            found = true;
            break;
        }
        if (found) break;
    }

    int neg_mult_x = [&]() {
        for (int i : { 1, 2, 3 }) {
            for (int j : { 1, 2, 3 }) {
                int mapped_diff = mapped.at(i).first - mapped.at(j).first;
                if (mapped_diff == 0) continue;
                int real_diff = coords[i][0] - coords[j][0];
                if (real_diff == 0) continue;

                if ((real_diff > 0) != (mapped_diff > 0)) return -1;
                return 1;
            }
        }
    }();

    int neg_mult_y = [&]() {
        for (int i : { 1, 2, 3 }) {
            for (int j : { 1, 2, 3 }) {
                int mapped_diff = mapped.at(i).second - mapped.at(j).second;
                if (mapped_diff == 0) continue;
                int real_diff = coords[i][1] - coords[j][1];
                if (real_diff == 0) continue;

                if ((real_diff > 0) != (mapped_diff > 0)) return -1;
                return 1;
            }
        }
    }();

    for (int k : { 1, 2, 3, start_node }) {
        coords[k][0] = coords[k][0] * neg_mult_x;
        coords[k][1] = coords[k][1] * neg_mult_y;
    }

    int shift_x = mapped.at(1).first * multiplier_for_mapped - coords[1][0] * multiplier_for_real;
    int shift_y = mapped.at(1).second * multiplier_for_mapped - coords[1][1] * multiplier_for_real;

    pair<int, int> coords7{
        coords[start_node][0] * multiplier_for_real + shift_x,
        coords[start_node][1] * multiplier_for_real + shift_y
    };

    cout << coords7.first << "," << coords7.second << endl;

    return 0;
}
