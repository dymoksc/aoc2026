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
    string name;
    Node(initializer_list<string> dependencies, const string &name) : dependencies(dependencies), name(name) {}
    virtual pair<int, int> resolve(const map<string, vector<unique_ptr<Node>>> &nodes, set<string> &names) = 0;
};

struct Coords : Node {
    int x;
    int y;
    Coords(int x, int y, const string &name) : Node({}, name), x(x), y(y) {
        assert(dependencies.size() == 0);
    }

    virtual pair<int, int> resolve(const map<string, vector<unique_ptr<Node>>> &nodes, set<string> &names) {
        return make_pair(x, y);
    }
};

struct Shift : Coords {
    Shift(initializer_list<string> dependencies, int x, int y, const string &name) : Coords(x, y, name) {
        Node::dependencies = dependencies;
        assert(dependencies.size() == 1);
    }

    virtual pair<int, int> resolve(const map<string, vector<unique_ptr<Node>>> &nodes, set<string> &names) {
        if (names.contains(name)) throw logic_error("Can't do");
        names.insert(name);
        for (auto& dependency_option : nodes.at(dependencies[0])) {
            try {
                auto [ox, oy] = dependency_option->resolve(nodes, names);
                names.erase(name);
                return make_pair(ox + x, oy + y);
            } catch (const logic_error& e) {}
        }
        cerr << string(names.size(), ' ') << "Couldn't resolve " << dependencies[0] << " from " << name << " at all" << endl;

        names.erase(name);

        throw logic_error("No way - " + name);
    }
};

struct Between : Node {
    Between(initializer_list<string> dependencies, const string &name) : Node(dependencies, name) {
        assert(dependencies.size() == 2);
    }

    virtual pair<int, int> resolve(const map<string, vector<unique_ptr<Node>>> &nodes, set<string> &names) {
        if (names.contains(name)) throw logic_error("Can't do");
        names.insert(name);

        pair<int, int> p1;
        bool found_p1 = false;
        for (auto& dependency_option : nodes.at(dependencies[0])) {
            try {
                p1 = dependency_option->resolve(nodes, names);
                found_p1 = true;
            } catch (const logic_error& e) {}
        }

        if (found_p1) {
            for (auto& dependency_option : nodes.at(dependencies[1])) {
                try {
                    auto [x2, y2] = dependency_option->resolve(nodes, names);
                    names.erase(name);
                    return make_pair((p1.first + x2) / 2, (p1.second + y2) / 2);
                } catch (const logic_error& e) {}
            }
            cerr << string(names.size(), ' ') << "Couldn't resolve " << dependencies[1] << " from " << name << " at all" << endl;
        } else {
            cerr << string(names.size(), ' ') << "Couldn't resolve " << dependencies[0] << " from " << name << " at all" << endl;
        }

        names.erase(name);

        throw logic_error("No way - " + name);
    }
};

struct After : Node {
    After(initializer_list<string> dependencies, const string &name) : Node(dependencies, name) {
        assert(dependencies.size() == 2);
    }

    virtual pair<int, int> resolve(const map<string, vector<unique_ptr<Node>>> &nodes, set<string> &names) {
        if (names.contains(name)) throw logic_error("Can't do");
        names.insert(name);

        pair<int, int> p1;
        bool found_p1 = false;
        for (auto& dependency_option : nodes.at(dependencies[0])) {
            try {
                p1 = dependency_option->resolve(nodes, names);
                found_p1 = true;
            } catch (const logic_error& e) {}
        }

        if (found_p1) {
            for (auto& dependency_option : nodes.at(dependencies[1])) {
                try {
                    auto [x2, y2] = dependency_option->resolve(nodes, names);
                    names.erase(name);
                    return make_pair(x2 + (x2 - p1.first), y2 + (y2 - p1.second));
                } catch (const logic_error& e) {}
            }
            cerr << string(names.size(), ' ') << "Couldn't resolve " << dependencies[1] << " from " << name << " at all" << endl;
        } else {
            cerr << string(names.size(), ' ') << "Couldn't resolve " << dependencies[0] << " from " << name << " at all" << endl;
        }

        names.erase(name);

        throw logic_error("No way - " + name);
    }
};

struct Before : Node {
    Before(initializer_list<string> dependencies, const string &name) : Node(dependencies, name) {
        assert(dependencies.size() == 2);
    }

    virtual pair<int, int> resolve(const map<string, vector<unique_ptr<Node>>> &nodes, set<string> &names) {
        if (names.contains(name)) throw logic_error("Can't do");
        names.insert(name);

        pair<int, int> p1;
        bool found_p1 = false;
        for (auto& dependency_option : nodes.at(dependencies[0])) {
            try {
                p1 = dependency_option->resolve(nodes, names);
                found_p1 = true;
            } catch (const logic_error& e) {}
        }

        if (found_p1) {
            for (auto& dependency_option : nodes.at(dependencies[1])) {
                try {
                    auto [x2, y2] = dependency_option->resolve(nodes, names);
                    names.erase(name);
                    return make_pair(p1.first - (x2 - p1.first), p1.second - (y2 - p1.second));
                } catch (const logic_error& e) {}
            }
            cerr << string(names.size(), ' ') << "Couldn't resolve " << dependencies[1] << " from " << name << " at all" << endl;
        } else {
            cerr << string(names.size(), ' ') << "Couldn't resolve " << dependencies[0] << " from " << name << " at all" << endl;
        }

        names.erase(name);

        throw logic_error("No way - " + name);
    }
};

int main() {
    string id;
    map<string, vector<unique_ptr<Node>>> nodes;
    while (getline(cin, id, ' ')) {
        string is;
        getline(cin, is, ' ');
        assert(is == "is");

        int x, y;
        string id1, id2;

        if (id == "SHOVEL" || id == "TKNC") {
            int a1 = 1;
        }

        switch (cin.peek()) {
            case 'a': // at
                getline(cin, is, ' ');
                assert(is == "at");
                cin >> x;
                assert(cin.get() == ',');
                cin >> y;
                assert(cin.get() == '\n');
                if (!nodes.contains(id)) nodes[id] = vector<unique_ptr<Node>>();
                nodes.at(id).push_back(make_unique<Coords>(x, y, id));
                break;

            case 'b': // between
                getline(cin, is, ' ');
                assert(is == "between");
                getline(cin, id1, ' ');
                getline(cin, is, ' ');
                assert(is == "and");
                getline(cin, id2);

                if (!nodes.contains(id)) nodes[id] = vector<unique_ptr<Node>>();
                nodes.at(id).push_back(make_unique<Between>(initializer_list{id1, id2}, id));
                if (!nodes.contains(id2)) nodes[id2] = vector<unique_ptr<Node>>();
                nodes.at(id2).push_back(make_unique<After>(initializer_list{id1, id}, id2));
                if (!nodes.contains(id1)) nodes[id1] = vector<unique_ptr<Node>>();
                nodes.at(id1).push_back(make_unique<Before>(initializer_list{id, id2}, id1));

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
                if (!nodes.contains(id)) nodes[id] = vector<unique_ptr<Node>>();
                nodes.at(id).push_back(make_unique<Shift>(initializer_list{id1}, x, y, id));
                if (!nodes.contains(id1)) nodes[id1] = vector<unique_ptr<Node>>();
                nodes.at(id1).push_back(make_unique<Shift>(initializer_list{id}, x * -1, y * -1, id1));
                break;

            default:
                assert(false);
        }
    }

    // for (string s : {"SHOVEL", "X"}) {
    for (string s : {"X"}) {
        if (!nodes.contains(s)) {
            cerr << "Can't find " << s << endl;
            exit(1);
        }
        assert(nodes.at(s).size() == 1);
        set<string> node_names;
        auto [x, y] = nodes.at(s).front()->resolve(nodes, node_names);
        cout << s << ": " << x << ',' << y << endl;
    }

    return 0;
}
