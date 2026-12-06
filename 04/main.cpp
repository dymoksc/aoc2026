#include <iostream>
#include <vector>
#include <set>

using namespace std;

// string colors = "roygbv";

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
    int result = 0;
    while (cin >> barcode) {
        set<char> dict { barcode.begin(), barcode.end() };
        dict.extract('?');
        if (dict.empty()) dict.insert('r');

        cout << "barcode: " << barcode << endl;
        cout << "dict: ";
        for (auto d : dict) { cout << d; }
        cout << endl;
        int instr = least_instr(barcode, dict);
        cout << instr << endl;
        result += instr;
    }

    cout << result << endl;

    return 0;
}
