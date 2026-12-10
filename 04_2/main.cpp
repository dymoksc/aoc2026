#include <algorithm>
#include <assert.h>
#include <iostream>
#include <ranges>
#include <set>
#include <string>
#include <vector>

using namespace std;

int main() {
    const string colors = "roygbv";

    // Read input
    string s;
    char c;
    while (cin.get(c)) if (c != '\n') s.push_back(c);

    cout << s << endl;

    for (int pattern_size = 1; pattern_size < s.size(); pattern_size++) {
        bool found = true;
        for (int i = 0; i < pattern_size; i++) {
            set<char> different_chars_at_pos;
            for (int j = i; j < s.size(); j += pattern_size) {
                // cerr << j << endl;
                if (s[j] != '?') {
                    different_chars_at_pos.insert(s[j]);
                    if (different_chars_at_pos.size() > 1) break;
                }
            }
            if (different_chars_at_pos.size() > 1) {
                found = false;
                break;
            }
        }

        if (found) {
            cout << pattern_size << endl;
            exit(0);
        }
    }

    for (int i = 0; i < s.size(); i++) {
        cerr << i << ": " << s[i] << endl;
    }

    vector<string> patterns = { "" };

    for (int i = 0; i < s.length(); i++) {
        cerr << string{ s.begin(), s.begin() + i + 1 } << endl;
        cerr << "Position: " << i << endl;

        // Adding new patterns
        set<char> to_add;
        if (s[i] == '?') {
            for (int k = i + (i + 1); k < s.size(); k += i + 1) {
                cerr << "\t\t// Found " << s[k] << " at " << k  << endl;
                if (s[k] == '?') continue;
                to_add.insert(s[k]);
            }
        }

        for (int j = 0; j < patterns.size(); j++) {
            if (patterns[j].size() != i) continue;
            if (s[i] == '?' && !to_add.empty()) {
                for (auto c : to_add) {
                    patterns.push_back(patterns[j] + c);
                }
            } else {
                patterns.push_back(patterns[j] + s[i]);
            }
        }

        // Remove all patterns that don't fit
        if (s[i] != '?') {
            auto [remove_begin, remove_end] = ranges::remove_if(patterns, [&i, &s](const string& pattern) {
                return pattern[i % pattern.size()] != '?' && pattern[i % pattern.size()] != s[i];
            });
            patterns.erase(remove_begin, remove_end);
        }

        for (const auto& p : patterns) {
            cerr << "\t" << p << endl;
        }

        if (i == 5) {
            cerr << "-----" << endl;
            for (const auto& p : patterns) {
                if (p.size() != 16) continue;
                cerr << p << endl;
            }
            exit(0);
        }
    }

    cerr << "Min size: " << patterns[0].size() << endl;
    cerr << patterns[0] << endl;
    cerr << s << endl;

    return 0;
}
