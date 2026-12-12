#include <iostream>
#include <algorithm>
#include <assert.h>
#include <map>
#include <numeric>
#include <ranges>
#include <set>
#include <sstream>
#include <vector>

using namespace std;

int to_int(auto split_element) {
    int n;
    const string_view sv(split_element);
    from_chars(sv.begin(), sv.end(), n);

    return n;
}

int main() {
    cerr << "Parsing..." << endl;
    map<int, set<int>> adjacency_list;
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

    cerr << "DFSing..." << endl;
    map<int, map<int, int>> paths;
    for (int path_node : adjacency_list | views::transform([&](auto part) { return part.first; })) {
        cerr << "\t" << path_node << "/" << adjacency_list.size() << endl;
        vector<pair<int, int>> nodes_to_explore = { {path_node, 1} };
        set<int> explored_nodes;
        if (!paths.contains(path_node)) paths[path_node] = { { path_node, 0 } };
        while (!nodes_to_explore.empty()) {
            auto [node, current_path_length] = nodes_to_explore.back();
            nodes_to_explore.pop_back();
            explored_nodes.insert(node);

            for (int neighbor : adjacency_list[node]) {
                paths[path_node][neighbor] = paths[path_node].contains(neighbor) ?
                    min(current_path_length, paths[path_node][neighbor]) :
                    current_path_length;
                if (!explored_nodes.contains(neighbor)) nodes_to_explore.push_back({ neighbor, current_path_length + 1});
            }
        }
    }

    cerr << "Side calculation..." << endl;
    int side = [&]() {
        auto corners = adjacency_list |
                   views::filter([](const auto &p) { return p.second.size() == 2; }) |
                   views::transform([](const auto &p) { return p.first; }) |
                   ranges::to<vector<int> >();
        if (paths[corners[0]][corners[1]] == paths[corners[0]][corners[2]]) return paths[corners[0]][corners[1]];
        if (paths[corners[0]][corners[2]] == paths[corners[0]][corners[3]]) return paths[corners[0]][corners[2]];
        return paths[corners[0]][corners[3]];
    }();

    cerr << "Identifying center..." << endl;
    for (auto alp : adjacency_list) {
        if (adjacency_list[alp.first].size() != 4) continue; // Investigate only central
        size_t d = ranges::distance(paths[alp.first] |
            views::filter([&](const auto& p) { return adjacency_list[p.first].size() == 3 && p.second == side / 2; }));
        if (d == 4) {
            cout << alp.first << endl;
            break;
        }
    }

    return 0;
}
