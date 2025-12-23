#include <iostream>
#include <string>
#include <cctype>
#include <set>
using namespace std;

set<string> keywords = {
    "int","float","if","else","while","for","return","char","double","void","break","continue","string"
};

bool isKeyword(const string &str) {
    return keywords.find(str) != keywords.end();
}

bool isIdentifier(const string &str) {
    if (!isalpha(str[0]) && str[0] != '_') return false;
    for (char c : str) if (!isalnum(c) && c != '_') return false;
    return true;
}

bool isNumber(const string &str) {
    bool hasDecimal = false;
    for (char c : str) {
        if (isdigit(c)) continue;
        else if (c == '.' && !hasDecimal) hasDecimal = true;
        else return false;
    }
    return true;
}

bool isOperator(char c) {
    string ops = "+-*/%=<>|!";
    return ops.find(c) != string::npos;
}

void lexicalAnalyzer(const string &input) {
    cout << "\n===== Lexical Analysis =====\n";
    string token = "";
    bool inString = false;

    for (size_t i = 0; i < input.size(); i++) {
        char c = input[i];

        // Handle string literals
        if (c == '"') {
            if (!token.empty()) { // process previous token
                if (isKeyword(token)) cout << token << " -> Keyword\n";
                else if (isIdentifier(token)) cout << token << " -> Identifier\n";
                else if (isNumber(token)) cout << token << " -> Number\n";
                else cout << token << " -> Unknown Token\n";
                token.clear();
            }
            string strLiteral = "\"";
            i++;
            while (i < input.size() && input[i] != '"') strLiteral += input[i++];
            strLiteral += '"'; // closing quote
            cout << strLiteral << " -> String Literal\n";
            continue;
        }

        if (isspace(c) || isOperator(c)) {
            if (!token.empty()) {
                if (isKeyword(token)) cout << token << " -> Keyword\n";
                else if (isIdentifier(token)) cout << token << " -> Identifier\n";
                else if (isNumber(token)) cout << token << " -> Number\n";
                else cout << token << " -> Unknown Token\n";
                token.clear();
            }
            if (isOperator(c)) cout << c << " -> Operator\n";
        } else {
            token += c;
        }
    }

    if (!token.empty()) {
        if (isKeyword(token)) cout << token << " -> Keyword\n";
        else if (isIdentifier(token)) cout << token << " -> Identifier\n";
        else if (isNumber(token)) cout << token << " -> Number\n";
        else cout << token << " -> Unknown Token\n";
    }
}

int main() {
    string input;
    cout << "Enter a line of code: ";
    getline(cin, input);
    lexicalAnalyzer(input);
    return 0;
}
