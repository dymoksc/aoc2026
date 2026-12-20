#include <iostream>
#include <string>
#include <cassert>
#include <cmath>
#include <cassert>

using namespace std;

size_t get_step_n(size_t pos, const string& seed) {
    if (pos < seed.size()) return 0;
    pos -= seed.size() - 1;
    size_t step_n = ceil((-1 + sqrt(1.0 + 8.0 * pos)) / 2);
    return step_n;
}

char get_char(size_t pos, const string& seed) {
    size_t step_n = get_step_n(pos, seed);
    if (step_n == 0) return seed[pos];

    size_t group_end = (step_n * (step_n + 1)) / 2;
    size_t group_start = group_end - step_n;
    size_t offset = pos - seed.size() - group_start;

    size_t referenced_pos = step_n - 1 + step_n - offset - 1;

    return get_char(referenced_pos, seed);
}

int main () {
    string seed;
    int start;
    int length;

    string s;
    getline(cin, s, ' ');
    assert(s == "Seed:");
    getline(cin, seed);
    getline(cin, s, ':');
    assert(s == "Password start");
    assert(cin.get() == ' ');
    cin >> start;
    assert(cin.get() == '\n');
    getline(cin, s, ':');
    assert(s == "Password length");
    assert(cin.get() == ' ');
    cin >> length;

    for (int i = 0; i < length; ++i) {
        cout << get_char(100000000000000 + start - 1 + i, seed);
    }
    cout << endl;

    return 0;
}