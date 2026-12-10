#include <iostream>
#include <algorithm>
#include <numeric>
#include <ranges>
#include <set>
#include <sstream>
#include <vector>

using namespace std;

enum class op {
    add,
    mul,
    div,
    replace,
    oct,
    bksp,
};

struct op_num {
    int n1;
    int n2;
    op operation;

    op_num(const string& s) {
        stringstream ss(s);
        char c;
        ss >> c;
        if (c != '[') {
            cerr << "Bad button: '" << s << "'" << endl;
            exit(1);
        }

        if (ss.peek() >= '0' && ss.peek() <= '9') {
            ss >> n1;
            if (ss.peek() == ']') {
                operation = op::add;
                return;
            }
            if (ss.peek() == '-' && ss.get() && ss.peek() == '>' && ss.get()) {
                ss >> n2;
                if (ss.peek() == ']') {
                    operation = op::replace;
                    return;
                }
            }
        } else if (ss.peek() == '*' && ss.get()) {
            ss >> n1;
            if (ss.peek() == ']') {
                operation = op::mul;
                return;
            }
        } else if (ss.peek() == '/' && ss.get()) {
            ss >> n1;
            if (ss.peek() == ']') {
                operation = op::div;
                return;
            }
        }
        string rest;
        ss >> rest;
        if (rest == "oct]") {
            operation = op::oct;
            return;
        }
        if (rest == "bksp]") {
            operation = op::bksp;
            return;
        }

        cerr << "Bad button: '" << s << "'" << endl;
        exit(1);
    }

    int press(int input) const {
        ostringstream ss;
        string s;
        switch (operation) {
            case op::add:
                s = to_string(input) + to_string(n1);
                return atoi(s.c_str());

            case op::mul:
                return input * n1;

            case op::div:
                return input / n1;

            case op::replace:
                s = to_string(input);
                s = s
                    | std::views::split(to_string(n1))
                    | std::views::join_with(to_string(n2))
                    | std::ranges::to<std::string>();
                return atoi(s.c_str());

            case op::oct:
                int ret;
                ss << oct << input;
                return atoi(ss.str().c_str());

            case op::bksp:
                if (input == 0) { return 0; }
                string s1 = to_string(input);
                string s2(s1.begin(), s1.end() - 1);
                return atoi(s2.c_str());
        }

        return 0;
    }

    friend ostream& operator<<(ostream& os, const op_num& o) {
        switch (o.operation) {
            case op::add:
                os << "[" << o.n1 << "]";
                return os;

            case op::mul:
                os << "[*" << o.n1 << "]";
                return os;

            case op::div:
                os << "[/" << o.n1 << "]";
                return os;

            case op::replace:
                os << "[" << o.n1 << "->" << o.n2 << "]";
                return os;

            case op::oct:
                os << "[oct]";
                return os;

            case op::bksp:
                os << "[bksp]";
                return os;

            default:
                os << "NOT A BUTTON";
                return os;
        }
    }
};

set<int> numbers;

void combinations(int number, int presses, const vector<op_num>& buttons) {
    if (presses == 0) {
        cerr << "\n\t" << number << endl;
        numbers.insert(number);
        return;
    }

    for (const op_num& button : buttons) {
        cerr << button;
        combinations(button.press(number), presses - 1, buttons);
    }
    combinations(number, presses - 1, buttons);
}

int main() {
    vector<op_num> buttons;
    string s;
    while (getline(cin, s, ' ')) {
        buttons.emplace_back(s);
    }

    combinations(0, 3, buttons);

    cout << ranges::fold_left(numbers, 0, plus<int>()) << endl;

    return 0;
}
