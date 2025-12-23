#include <iostream>
#include <stack>
#include <vector>
#include <string>
#include <cctype>
using namespace std;

struct Quadruple {
    string op;
    string arg1;
    string arg2;
    string result;
};

struct Triple {
    string op;
    string arg1;
    string arg2;
};

int tempCount = 0;

string newTemp() {
    return "t" + to_string(++tempCount);
}

bool isOperator(char c) {
    return c == '+' || c == '-' || c == '*' || c == '/';
}

int precedence(char op) {
    if (op == '+' || op == '-') return 1;
    if (op == '*' || op == '/') return 2;
    return 0;
}

void generateQuadruplesAndTriples(string expr) {
    stack<string> operands;
    stack<char> operators;
    vector<Quadruple> quadList;
    vector<Triple> tripleList;

    for (int i = 0; i < expr.length(); i++) {
        char c = expr[i];

        if (isspace(c)) continue;

        if (isalnum(c)) {
            string operand;
            while (i < expr.length() && (isalnum(expr[i]) || expr[i] == '_')) {
                operand += expr[i];
                i++;
            }
            i--;
            operands.push(operand);
        }
        else if (c == '(') {
            operators.push(c);
        }
        else if (c == ')') {
            while (!operators.empty() && operators.top() != '(') {
                string op2 = operands.top(); operands.pop();
                string op1 = operands.top(); operands.pop();
                char op = operators.top(); operators.pop();

                string temp = newTemp();
                operands.push(temp);

                quadList.push_back({string(1, op), op1, op2, temp});
                tripleList.push_back({string(1, op), op1, op2});
            }
            if (!operators.empty())
                operators.pop();   // remove '('
        }
        else if (isOperator(c)) {
            while (!operators.empty() &&
                   precedence(operators.top()) >= precedence(c)) {
                string op2 = operands.top(); operands.pop();
                string op1 = operands.top(); operands.pop();
                char op = operators.top(); operators.pop();

                string temp = newTemp();
                operands.push(temp);

                quadList.push_back({string(1, op), op1, op2, temp});
                tripleList.push_back({string(1, op), op1, op2});
            }
            operators.push(c);
        }
    }

    while (!operators.empty()) {
        string op2 = operands.top(); operands.pop();
        string op1 = operands.top(); operands.pop();
        char op = operators.top(); operators.pop();

        string temp = newTemp();
        operands.push(temp);

        quadList.push_back({string(1, op), op1, op2, temp});
        tripleList.push_back({string(1, op), op1, op2});
    }

    cout << "\n--- Quadruple Representation ---\n";
    cout << "Op\tArg1\tArg2\tRes\n";
    for (auto &q : quadList) {
        cout << q.op << "\t" << q.arg1 << "\t" << q.arg2 << "\t" << q.result << endl;
    }

    cout << "\n--- Triple Representation ---\n";
    cout << "No.\tOp\tArg1\tArg2\n";
    for (int i = 0; i < tripleList.size(); i++) {
        cout << i << "\t" << tripleList[i].op << "\t"
             << tripleList[i].arg1 << "\t"
             << tripleList[i].arg2 << endl;
    }
}

int main() {
    string expression;
    cout << "Enter arithmetic expression: ";
    getline(cin, expression);

    generateQuadruplesAndTriples(expression);
    return 0;
}
