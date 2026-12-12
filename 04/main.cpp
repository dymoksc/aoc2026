#include <iostream>
#include <vector>
#include <set>
#include <map>
#include <algorithm>

using namespace std;

string colors = "roygbv";

int pattern_instr(const string& s, int max = numeric_limits<int>::max()) {
    for (int i = 1; i < s.size(); i++) {
        if (i >= max) {
            return numeric_limits<int>::max();
        }
        bool success = true;
        for (int j = 0; j < s.size() - i; j++) {
            if (s[i + j] != s[j % i]) {
                success = false;
                break;
            }
        }
        if (success) {
            return i;
        }
    }
    return s.size();
}

int least_instr(string s, const std::ranges::range auto& dict, int pos = 0, int max = numeric_limits<int>::max()) {
    while (s[pos] != '?' && pos < s.size()) {
        ++pos;
    }

    if (pos == s.size()) {
        return pattern_instr(s);
    }

    int best_instr = numeric_limits<int>::max();
    for (char c : dict) {
        s[pos] = c;
        best_instr = min(best_instr, least_instr(s, dict, pos + 1, best_instr));
    }
    return best_instr;
}

int main() {
    string barcode;
    char c;
    set<char> dict;
    while (cin.get(c)) {
        if (c == '\n') continue;
        barcode += c;
        dict.insert(c);
    }

    vector pattern { barcode.size(), map<char, int>{} };
    for (int i = 0; i < barcode.length(); i++) {
        set<char> possibles;

        // ID possibilities
        if (barcode[i] != '?') {
            possibles.insert(barcode[i]);
        } else {
            for (int j = i * 2; j < barcode.length(); j += i) {
                if (barcode[j] != '?') {
                    possibles.insert(barcode[j]);
                }
            }
            if (possibles.empty()) {
                possibles = { colors.begin(), colors.end() };
            }
        }

        // Clean record
        if (pattern[i].empty()) {
            for (auto p : possibles) {
                pattern[i][p] = i;
            }
            continue;
        }

        // Pruning
        ranges::remove_if(pattern[i], [&possibles](auto& ptr) {
           return !possibles.contains(ptr.first);
        });

        // cout << barcode[i] << ": ";
        // for (auto c : pattern.back()) {
        //     cout << c << " ";
        // }
        // cout << endl;
    }

    return 0;
}
