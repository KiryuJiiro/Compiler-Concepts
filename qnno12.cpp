#include <iostream>
#include <string>
#include <cctype>
using namespace std;

string getType(const string &token) {
    if (token.empty()) return "unknown";

    if (isdigit(token[0])) {
        if (token.find('.') != string::npos)
            return "float";
        else
            return "int";
    }
    else if (isalpha(token[0])) {
        // Naming convention: i_ = int, f_ = float, c_ = char
        if (token[0] == 'i') return "int";
        if (token[0] == 'f') return "float";
        if (token[0] == 'c') return "char";
    }
    return "unknown";
}

string typeCheck(const string &t1, const string &t2, char op) {
    if (t1 == "unknown" || t2 == "unknown")
        return "Error: Unknown type";

    if (t1 == t2)
        return t1;

    if ((t1 == "float" && t2 == "int") || (t1 == "int" && t2 == "float"))
        return "float";

    if ((t1 == "char" && t2 == "int") || (t1 == "int" && t2 == "char"))
        return "int";

    if ((t1 == "char" && t2 == "float") || (t1 == "float" && t2 == "char"))
        return "float";

    return "Error: Incompatible types";
}

int main() {
    string op1, op2;
    char oper;

    cout << "Enter first operand: ";
    cin >> op1;

    cout << "Enter operator (+, -, *, /): ";
    cin >> oper;

    cout << "Enter second operand: ";
    cin >> op2;

    string type1 = getType(op1);
    string type2 = getType(op2);

    cout << "\nOperand 1 Type: " << type1;
    cout << "\nOperand 2 Type: " << type2;

    string resultType = typeCheck(type1, type2, oper);
    cout << "\n\nResult Type after checking/conversion: " << resultType << endl;

    return 0;
}
