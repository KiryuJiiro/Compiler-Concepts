#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct TAC {
    string result;
    string op;
    string arg1;
    string arg2;
};

void generateAssembly(const vector<TAC> &code) {
    cout << "\n--- Assembly Instructions ---\n";
    for (auto &stmt : code) {
        if (stmt.op == "=" && stmt.arg2.empty()) {
            // Simple assignment
            cout << "MOV " << stmt.result << ", " << stmt.arg1 << " ; assign value" << endl;
        } else if (stmt.op == "+") {
            cout << "MOV R0, " << stmt.arg1 << endl;
            cout << "ADD R0, " << stmt.arg2 << endl;
            cout << "MOV " << stmt.result << ", R0 ; addition result" << endl;
        } else if (stmt.op == "-") {
            cout << "MOV R0, " << stmt.arg1 << endl;
            cout << "SUB R0, " << stmt.arg2 << endl;
            cout << "MOV " << stmt.result << ", R0 ; subtraction result" << endl;
        } else if (stmt.op == "*") {
            cout << "MOV R0, " << stmt.arg1 << endl;
            cout << "MUL R0, " << stmt.arg2 << endl;
            cout << "MOV " << stmt.result << ", R0 ; multiplication result" << endl;
        } else if (stmt.op == "/") {
            cout << "MOV R0, " << stmt.arg1 << endl;
            cout << "DIV R0, " << stmt.arg2 << endl;
            cout << "MOV " << stmt.result << ", R0 ; division result" << endl;
        } else {
            cout << "; Unknown operation: " << stmt.result << " = " << stmt.arg1 << " " 
                 << stmt.op << " " << stmt.arg2 << endl;
        }
    }
}

int main() {
    vector<TAC> code = {
        {"l1", "+", "x", "z"},
        {"l2", "*", "x1", "c"},
        {"l3", "=", "x2", ""}
    };

    cout << "--- Three-Address Code ---\n";
    for (auto &stmt : code) {
        if (stmt.op == "=" && stmt.arg2.empty())
            cout << stmt.result << " = " << stmt.arg1 << " ; assignment" << endl;
        else
            cout << stmt.result << " = " << stmt.arg1 << " " << stmt.op << " " 
                 << stmt.arg2 << " ; operation" << endl;
    }

    generateAssembly(code);
    return 0;
}
