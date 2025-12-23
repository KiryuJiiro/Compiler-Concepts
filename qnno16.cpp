#include <iostream>
#include <stack>
#include <string>
#include <cctype>
using namespace std;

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

void generateTAC(string expr) {
    stack<string> operands;
    stack<char> operators;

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
                cout << temp << " := " << op1 << " " << op << " " << op2 << endl;
                operands.push(temp);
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
                cout << temp << " := " << op1 << " " << op << " " << op2 << endl;
                operands.push(temp);
            }
            operators.push(c);
        }
    }

    while (!operators.empty()) {
        string op2 = operands.top(); operands.pop();
        string op1 = operands.top(); operands.pop();
        char op = operators.top(); operators.pop();

        string temp = newTemp();
        cout << temp << " := " << op1 << " " << op << " " << op2 << endl;
        operands.push(temp);
    }

    cout << "\nResult is available in variable: " << operands.top() << endl;
}

int main() {
    string expression;
    cout << "Enter arithmetic expression: ";
    getline(cin, expression);

    cout << "\n--- Three Address Code Output ---\n";
    generateTAC(expression);

    return 0;
}
