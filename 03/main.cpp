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
            if (m[i][j] == '.') continue;
            for (int k = 1; k < min(m.size(), m[i].size()) - max(i, j); k++) {
                if (m[i + k][j] == '#' && m[i][j + k] == '#' && m[i + k][j + k] == '#') {
                    // cerr << "Square at: " << i << "," << j << " " <<
                    //     (i + k) << "," << j << " " <<
                    //     i << "," << (j + k) << " " <<
                    //     (i + k) << "," << (j + k) << " " << endl;
                    ++squares;
                }
            }
        }
    }

    cout << squares << endl;

    return 0;
}
