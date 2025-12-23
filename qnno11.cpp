#include <iostream>
#include <string>
#include <stack>
#include <stdexcept>
#include <cctype>
using namespace std;

int getPrecedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

void applyOp(stack<int> &operands, stack<char> &ops) {
    if (ops.empty() || operands.size() < 2) {
        throw runtime_error("Invalid expression");
    }

    char op = ops.top();
    ops.pop();

    int val2 = operands.top(); operands.pop();
    int val1 = operands.top(); operands.pop();

    if (op == '+')
        operands.push(val1 + val2);
    else if (op == '-')
        operands.push(val1 - val2);
    else if (op == '*')
        operands.push(val1 * val2);
    else if (op == '/') {
        if (val2 == 0) throw runtime_error("Division by zero");
        operands.push(val1 / val2);
    }
}

int main() {
    cout << "Enter expression: ";
    string line;
    getline(cin, line);

    stack<int> operands;
    stack<char> ops;

    try {
        for (int i = 0; i < line.length(); ++i) {
            char c = line[i];

            if (isspace(c)) {
                continue;
            }
            else if (isdigit(c)) {
                int val = 0;
                while (i < line.length() && isdigit(line[i])) {
                    val = val * 10 + (line[i] - '0');
                    i++;
                }
                i--;
                operands.push(val);
            }
            else if (c == '(') {
                ops.push(c);
            }
            else if (c == ')') {
                while (!ops.empty() && ops.top() != '(') {
                    applyOp(operands, ops);
                }
                if (ops.empty())
                    throw runtime_error("Mismatched parentheses");
                ops.pop();
            }
            else {
                while (!ops.empty() &&
                       getPrecedence(ops.top()) >= getPrecedence(c)) {
                    applyOp(operands, ops);
                }
                ops.push(c);
            }
        }

        while (!ops.empty()) {
            if (ops.top() == '(')
                throw runtime_error("Mismatched parentheses");
            applyOp(operands, ops);
        }

        if (operands.size() != 1)
            throw runtime_error("Invalid expression");

        cout << "Result: " << operands.top() << endl;
    }
    catch (const exception &e) {
        cerr << "Error: " << e.what() << endl;
    }

    return 0;
}
