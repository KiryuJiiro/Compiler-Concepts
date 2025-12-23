#include <iostream>
#include <string>
#include <cctype>
using namespace std;

string expr;
int indexExpr = 0;
int tempCount = 0;

string newTemp() {
    return "t" + to_string(++tempCount);
}

string E();
string T();
string F();

char currentChar() {
    if (indexExpr < expr.length())
        return expr[indexExpr];
    return '\0';
}

void match(char expected) {
    if (currentChar() == expected)
        indexExpr++;
    else {
        cout << "Parsing error: expected '" << expected
             << "' at index " << indexExpr << endl;
        exit(1);
    }
}

string F() {
    if (currentChar() == '(') {
        match('(');
        string place = E();
        match(')');
        return place;
    }
    else if (isalnum(currentChar())) {
        string id;
        while (isalnum(currentChar())) {
            id += currentChar();
            indexExpr++;
        }
        return id;
    }
    else {
        cout << "Parsing error near position " << indexExpr << endl;
        exit(1);
    }
}

string T() {
    string place1 = F();
    while (currentChar() == '*' || currentChar() == '/') {
        char op = currentChar();
        match(op);
        string place2 = F();
        string temp = newTemp();
        cout << temp << " = " << place1 << " " << op << " " << place2 << endl;
        place1 = temp;
    }
    return place1;
}

string E() {
    string place1 = T();
    while (currentChar() == '+' || currentChar() == '-') {
        char op = currentChar();
        match(op);
        string place2 = T();
        string temp = newTemp();
        cout << temp << " = " << place1 << " " << op << " " << place2 << endl;
        place1 = temp;
    }
    return place1;
}

int main() {
    cout << "Provide arithmetic expression: ";
    getline(cin, expr);

    cout << "\n--- Syntax Directed Translation Output ---\n";
    string result = E();

    if (indexExpr != expr.length()) {
        cout << "Parsing error: extra symbol found at index "
             << indexExpr << endl;
    } else {
        cout << "\nComputation result stored in: " << result << endl;
    }
    return 0;
}
