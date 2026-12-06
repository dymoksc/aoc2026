#include <iostream>
#include <map>

using namespace std;

const map<char, int> vals = {
    {'r', 0},
    {'o', 1},
    {'y', 2},
    {'g', 3},
    {'b', 4},
    {'v', 5},
};

int main() {
    // Read input
    string program;
    cin >> program;

    int pos = 0;
    int dis = 0;
    for (auto c : program) {
        int distance = (vals.at(c) - pos + vals.size()) % vals.size() ?: vals.size();
        cout << "Distance to " << c << ": " << distance << endl;
        pos = vals.at(c);
        dis += distance;
    }

    cout << dis << endl;

    return 0;
}
