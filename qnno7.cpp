#include <bits/stdc++.h>
using namespace std;

bool isIdentifier(const string &s) {
    if (!(isalpha(s[0]) || s[0] == '_'))
        return false;

    for (int i = 1; i < s.length(); i++) {
        if (!(isalnum(s[i]) || s[i] == '_'))
            return false;
    }
    return true;
}

bool isNumber(const string &s) {
    if (s.empty())
        return false;

    for (char c : s) {
        if (!isdigit(c))
            return false;
    }
    return true;
}

void simulateDFA(const string &token) {
    if (isIdentifier(token))
        cout << token << " -> Identifier\n";
    else if (isNumber(token))
        cout << token << " -> Number\n";
    else
        cout << token << " -> Invalid Token\n";
}

int main() {
    cout << "DFA Simulation for Token Recognition\n\n";
    cout << "Enter tokens separated by spaces:\n> ";

    string token;
    while (cin >> token) {
        simulateDFA(token);
    }

    return 0;
}
