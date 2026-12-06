#include <algorithm>
#include <iostream>
#include <map>
#include <ranges>

using namespace std;

const map<char, int> vals = {
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5},
};

size_t get_distance(int pos, char c) {
    return (vals.at(c) - pos + vals.size()) % vals.size() ? : vals.size();
}

int main() {
    // Read input
    string program;
    cin >> program;

    ranges::sort(program, [](const char& a, const char& b) {
        return get_distance(0, a) > get_distance(0, b);
    });

    int pos = 0;
    int dis = 0;
    for (auto c : program) {
        int distance = get_distance(pos, c);
        pos = vals.at(c);
        dis += distance;
    }

    cout << dis << endl;

    return 0;
}
