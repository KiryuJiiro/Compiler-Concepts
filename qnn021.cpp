#include <iostream>
#include <vector>
#include <string>
#include <map>
using namespace std;

struct TAC {
    string tempVar;
    string op;
    string arg1;
    string arg2;
};

bool isNumber(const string s) {
    if (s.empty()) return false;
    for (char c : s) {
        if (!isdigit((unsigned char)c))
            return false;
    }
    return true;
}

void constantFolding(vector<TAC> &code) {
    for (auto &stmt : code) {
        if (isNumber(stmt.arg1) && isNumber(stmt.arg2)) {
            int a = stoi(stmt.arg1);
            int b = stoi(stmt.arg2);
            int res = 0;
            bool valid = true;

            if (stmt.op == "+") res = a + b;
            else if (stmt.op == "-") res = a - b;
            else if (stmt.op == "*") res = a * b;
            else if (stmt.op == "/") {
                if (b != 0) res = a / b;
                else {
                    cout << "Warning: Division by zero at " << stmt.tempVar << endl;
                    valid = false;
                }
            } else valid = false;

            if (valid) {
                cout << "Folded constants: " << stmt.arg1 << " " << stmt.op << " " << stmt.arg2
                     << " -> " << res << endl;
                stmt.op = "=";
                stmt.arg1 = to_string(res);
                stmt.arg2 = "";
            }
        }
    }
}

void deadCodeRemoval(vector<TAC> &code) {
    map<string, bool> used;
    for (auto &stmt : code) {
        if (!stmt.arg1.empty() && !isNumber(stmt.arg1)) used[stmt.arg1] = true;
        if (!stmt.arg2.empty() && !isNumber(stmt.arg2)) used[stmt.arg2] = true;
    }

    vector<TAC> optimized;
    for (auto &stmt : code) {
        if (stmt.op == "=" || stmt.op == "+" || stmt.op == "-" || stmt.op == "*" || stmt.op == "/") {
            if (used.find(stmt.tempVar) != used.end() || stmt.tempVar.empty()) {
                optimized.push_back(stmt);
            } else {
                cout << "Removed unused code: " << stmt.tempVar << " = "
                     << stmt.arg1 << " " << stmt.op << " " << stmt.arg2 << endl;
            }
        } else {
            optimized.push_back(stmt);
        }
    }
    code = optimized;
}

void showTAC(const vector<TAC> &code) {
    cout << "\n--- Current Three Address Code ---\n";
    for (auto &stmt : code) {
        if (stmt.op == "=" && stmt.arg2.empty())
            cout << stmt.tempVar << " = " << stmt.arg1 << endl;
        else
            cout << stmt.tempVar << " = " << stmt.arg1 << " " << stmt.op << " " << stmt.arg2 << endl;
    }
}

int main() {
    vector<TAC> code = {
        {"x1", "+", "6", "9"},
        {"x2", "*", "y1", "30"},
        {"p", "=", "y2", ""},
        {"q", "=", "110", ""},
        {"s", "+", "i", "5"}
    };

    cout << "--- Initial TAC ---\n";
    showTAC(code);

    constantFolding(code);
    deadCodeRemoval(code);

    cout << "\n--- Optimized TAC ---\n";
    showTAC(code);

    return 0;
}
