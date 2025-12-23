#include <iostream>
#include <string>
#include <cctype>

using namespace std;

int tempCount = 1;

string newTemp() {
    return "T" + to_string(tempCount++);
}

bool isOperator(char c) {
    return (c == '+' || c == '-' || c == '*' || c == '/');
}

void generateCode(char op1, char op, char op2, const string& result) {
    cout << result << " = " << op1 << " " << op << " " << op2 << endl;
}

void onePassAssembler(const string& exp) {
    string temp;
    char lhs, op1, op2, op;
    int i = 0;

    while (i < exp.size() && exp[i] == ' ')
        i++;

    lhs = exp[i++];   // LHS variable

    while (i < exp.size() && (exp[i] == ' ' || exp[i] == '='))
        i++;

    op1 = exp[i++];   // first operand

    while (i < exp.size()) {
        if (isOperator(exp[i])) {
            op = exp[i++];
            while (i < exp.size() && exp[i] == ' ')
                i++;
            op2 = exp[i++];

            temp = newTemp();
            generateCode(op1, op, op2, temp);
            op1 = temp[0];   // use temp as next operand
        } else {
            i++;
        }
    }

    cout << lhs << " = " << temp << endl;
}

int main() {
    string expr;
    cout << "Enter an arithmetic expression : ";
    getline(cin, expr);

    cout << "\n Intermediate Code Generated :\n";
    onePassAssembler(expr);

    return 0;
}
