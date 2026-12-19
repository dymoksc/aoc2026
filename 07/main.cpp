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
#include <memory>
#include <queue>

using namespace std;

struct Node {
    vector<string> dependencies;
    Node(initializer_list<string> dependencies) : dependencies(dependencies) {}
    virtual pair<int, int> resolve(const map<string, unique_ptr<Node>>& nodes) = 0;
};

struct Coords : Node {
    int x;
    int y;
    Coords(int x, int y) : Node({}), x(x), y(y) {
        assert(dependencies.size() == 0);
    }

    virtual pair<int, int> resolve(const map<string, unique_ptr<Node>>& nodes) {
        return make_pair(x, y);
    }
};

struct Shift : Coords {
    Shift(initializer_list<string> dependencies, int x, int y) : Coords(x, y) {
        Node::dependencies = dependencies;
        assert(dependencies.size() == 1);
    }

    virtual pair<int, int> resolve(const map<string, unique_ptr<Node>>& nodes) {
        if (!nodes.contains(dependencies[0])) {
            cerr << "Can't find " << dependencies[0] << endl;
            exit(1);
        }
        auto [ox, oy] = nodes.at(dependencies[0])->resolve(nodes);
        return make_pair(ox + x, oy + y);
    }
};

struct Between : Node {
    Between(initializer_list<string> dependencies) : Node(dependencies) {
        assert(dependencies.size() == 2);
    }

    virtual pair<int, int> resolve(const map<string, unique_ptr<Node>>& nodes) {
        if (!nodes.contains(dependencies[0])) {
            cerr << "Can't find " << dependencies[0] << endl;
            exit(1);
        }
        auto [x1, y1] = nodes.at(dependencies[0])->resolve(nodes);
        if (!nodes.contains(dependencies[1])) {
            cerr << "Can't find " << dependencies[1] << endl;
            exit(1);
        }
        auto [x2, y2] = nodes.at(dependencies[1])->resolve(nodes);
        return make_pair((x1 + x2) / 2, (y1 + y2) / 2);
    }
};

struct After : Node {
    After(initializer_list<string> dependencies) : Node(dependencies) {
        assert(dependencies.size() == 2);
    }

    virtual pair<int, int> resolve(const map<string, unique_ptr<Node>>& nodes) {
        if (!nodes.contains(dependencies[0])) {
            cerr << "Can't find " << dependencies[0] << endl;
            exit(1);
        }
        auto [x1, y1] = nodes.at(dependencies[0])->resolve(nodes);
        if (!nodes.contains(dependencies[1])) {
            cerr << "Can't find " << dependencies[1] << endl;
            exit(1);
        }
        auto [x2, y2] = nodes.at(dependencies[1])->resolve(nodes);
        return make_pair(x2 + (x2 - x1), y2 + (y2 - y1));
    }
};

struct Before : Node {
    Before(initializer_list<string> dependencies) : Node(dependencies) {
        assert(dependencies.size() == 2);
    }

    virtual pair<int, int> resolve(const map<string, unique_ptr<Node>>& nodes) {
        if (!nodes.contains(dependencies[0])) {
            cerr << "Can't find " << dependencies[0] << endl;
            exit(1);
        }
        auto [x1, y1] = nodes.at(dependencies[0])->resolve(nodes);
        if (!nodes.contains(dependencies[1])) {
            cerr << "Can't find " << dependencies[1] << endl;
            exit(1);
        }
        auto [x2, y2] = nodes.at(dependencies[1])->resolve(nodes);
        return make_pair(x1 - (x2 - x1), y1 - (y2 - y1));
    }
};

int main() {
    string id;
    map<string, unique_ptr<Node>> nodes;
    while (getline(cin, id, ' ')) {
        string is;
        getline(cin, is, ' ');
        assert(is == "is");

        int x, y;
        string id1, id2;
        switch (cin.peek()) {
            case 'a': // at
                getline(cin, is, ' ');
                assert(is == "at");
                cin >> x;
                assert(cin.get() == ',');
                cin >> y;
                assert(cin.get() == '\n');
                nodes[id] = make_unique<Coords>(x, y);
                break;

            case 'b': // between
                getline(cin, is, ' ');
                assert(is == "between");
                getline(cin, id1, ' ');
                getline(cin, is, ' ');
                assert(is == "and");
                getline(cin, id2);
                nodes[id] = make_unique<Between>(initializer_list{id1, id2});
                if (!nodes.contains((id2))) {
                    nodes[id2] = make_unique<After>(initializer_list{id1, id});
                }
                if (!nodes.contains((id1))) {
                    nodes[id1] = make_unique<Before>(initializer_list{id, id2});
                }
                break;

            case '+':
            case '-':
                cin >> x;
                assert(cin.get() == ',');
                cin >> y;
                assert(cin.get() == ' ');
                getline(cin, is, ' ');
                assert(is == "from");
                getline(cin, id1);
                nodes[id] = make_unique<Shift>(initializer_list{id1}, x, y);
                if (!nodes.contains((id1))) {
                    nodes[id1] = make_unique<Shift>(initializer_list{id}, x * -1, y * -1);
                }
                break;

            default:
                assert(false);
        }
    }

    for (string s : {"SHOVEL", "X"}) {
        if (!nodes.contains(s)) {
            cerr << "Can't find " << s << endl;
            exit(1);
        }
        auto [x, y] = nodes.at(s)->resolve(nodes);
        cout << s << ": " << x << ',' << y << endl;
    }

    return 0;
}
