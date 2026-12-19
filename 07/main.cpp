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
#include <stack>

using namespace std;

struct INode {
    virtual pair<int, int> resolve(const map<string, unique_ptr<INode>>& nodes) = 0;
    virtual const vector<string>& get_dependencies() const = 0;
    virtual bool is_resolved() const = 0;
};

struct CachedNode : INode {
    unique_ptr<INode> internal;
    bool resolved = false;
    pair<int, int> result;
    CachedNode(unique_ptr<INode>&& internal) : internal(std::move(internal)) {}
    pair<int, int> resolve(const map<string, unique_ptr<INode>> &nodes) override {
        if (resolved) return result;
        result = internal->resolve(nodes);
        resolved = true;
        return result;
    }
    const vector<string>& get_dependencies() const override {
        return internal->get_dependencies();
    }
    bool is_resolved() const override {
        return resolved || internal->get_dependencies().empty();
    }
};

struct Node : INode {
    vector<string> dependencies;
    map<string, pair<int, int>> dependency_values;
    Node(initializer_list<string> dependencies) : dependencies(dependencies) {}
    const vector<string>& get_dependencies() const override { return dependencies; }
    bool is_resolved() const override {
        return false;
    }
};

struct Coords : Node {
    int x;
    int y;
    Coords(int x, int y) : Node({}), x(x), y(y) {
        assert(dependencies.size() == 0);
    }

    virtual pair<int, int> resolve(const map<string, unique_ptr<INode>>& nodes) {
        return make_pair(x, y);
    }
};

struct Shift : Coords {
    Shift(initializer_list<string> dependencies, int x, int y) : Coords(x, y) {
        Node::dependencies = dependencies;
        assert(dependencies.size() == 1);
    }

    virtual pair<int, int> resolve(const map<string, unique_ptr<INode>>& nodes) {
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

    virtual pair<int, int> resolve(const map<string, unique_ptr<INode>>& nodes) {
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

    virtual pair<int, int> resolve(const map<string, unique_ptr<INode>>& nodes) {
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

    virtual pair<int, int> resolve(const map<string, unique_ptr<INode>>& nodes) {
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
    map<string, unique_ptr<INode>> nodes;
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
                nodes[id] = make_unique<CachedNode>(std::move(make_unique<Coords>(x, y)));
                break;

            case 'b': // between
                getline(cin, is, ' ');
                assert(is == "between");
                getline(cin, id1, ' ');
                getline(cin, is, ' ');
                assert(is == "and");
                getline(cin, id2);
                nodes[id] = make_unique<CachedNode>(std::move(make_unique<Between>(initializer_list{id1, id2})));
                if (!nodes.contains((id2))) {
                    nodes[id2] = make_unique<CachedNode>(std::move(make_unique<After>(initializer_list{id1, id})));
                }
                if (!nodes.contains((id1))) {
                    nodes[id1] = make_unique<CachedNode>(std::move(make_unique<Before>(initializer_list{id, id2})));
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
                nodes[id] = make_unique<CachedNode>(std::move(make_unique<Shift>(initializer_list{id1}, x, y)));
                break;

            default:
                assert(false);
        }
    }

    stack<string> nodes_to_resolve;
    nodes_to_resolve.push("X");
    while (!nodes_to_resolve.empty()) {
        INode& node = *nodes.at(nodes_to_resolve.top());
        if (!node.is_resolved()) {
            vector<string> dependencies = node.get_dependencies();
            bool dependencies_resolved = accumulate(
                dependencies.begin(),
                dependencies.end(),
                true,
                [&](bool resolution, const string& dep) {
                    return resolution && nodes.at(dep)->is_resolved();
                });

            // Unpacking - all dependencies resolved
            if (dependencies_resolved) {
                cerr << "Removing " << nodes_to_resolve.top() << endl;
                node.resolve(nodes);
                nodes_to_resolve.pop();
            } else { // Packing
                cerr << "Adding ";
                for (const auto& d : dependencies) cerr << d << " ";
                cerr << endl;
                nodes_to_resolve.push_range(dependencies);
            }
        }
    }

    cout << nodes.at("X")->resolve(nodes).first << "," << nodes.at("X")->resolve(nodes).second << endl;

    // for (string s : {"SHOVEL", "X"}) {
    //     if (!nodes.contains(s)) {
    //         cerr << "Can't find " << s << endl;
    //         exit(1);
    //     }
    //
    //     auto [x, y] = nodes.at(s)->resolve(nodes);
    //     cout << s << ": " << x << ',' << y << endl;
    // }

    return 0;
}
