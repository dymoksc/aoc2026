#include <assert.h>
#include <iostream>
#include <vector>

using namespace std;

int main() {
    // Read input
    vector<string> m;
    string program;
    while (cin >> program) m.push_back(program);

    int squares = 0;
    for (int i = 0; i < m.size(); i++) {
        for (int j = 0; j < m[i].size(); j++) {
            for (int k = 1; k < min(m.size(), m[i].size()) - max(i, j); ++k) {
                for (int rot = 0; rot < k; ++rot) {
                    if (m[i][j + rot] == '#' && m[i + rot][j + k] == '#' &&
                        m[i + k - rot][j] == '#' && m[i + k][j + k - rot] == '#') {
                        // cerr << i << "," << (j + rot) << " "
                            // << (i + rot) << "," << (j + k) << " "
                            // << (i + k - rot) << "," << (j) << " "
                            // << (i + k) << "," << (j + k - rot) << endl;
                        // cerr << i << "-" << j << "-" << k << "-" << rot << endl;
                        ++squares;
                    }
                }
            }
        }
    }

    cout << squares << endl;

    return 0;
}
