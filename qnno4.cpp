#include <iostream>
#include <string>
#include <cctype>
using namespace std;

bool isOperator(char c) { return c=='+'||c=='-'||c=='*'||c=='/'; }

bool isIdentifier(const string &s) {
    if (!isalpha(s[0]) && s[0]!='_') return false;
    for (char c : s) if (!isalnum(c) && c!='_') return false;
    return true;
}

bool isNumber(const string &s) {
    for (char c : s) if (!isdigit(c)) return false;
    return true;
}

void analyzeExpression(const string &expr) {
    cout << "\nAnalyzing: " << expr << "\n";
    bool expectOperand = true;
    for (size_t i = 0; i < expr.size(); ) {
        char ch = expr[i];
        if (isspace(ch)) { i++; continue; }

        if (isalnum(ch) || ch=='_') {
            string token;
            while (i<expr.size() && (isalnum(expr[i])||expr[i]=='_')) token += expr[i++];
            if (isdigit(token[0]) && !isNumber(token)) { 
                cout<<"Invalid number: "<<token<<"\n"; return; 
            }
            else if (!isdigit(token[0]) && !isIdentifier(token)) { 
                cout<<"Invalid identifier: "<<token<<"\n"; return; 
            }
            if (!expectOperand) { 
                cout<<"Unexpected operand: "<<token<<"\n"; return; 
            }
            expectOperand = false;
        }
        else if (isOperator(ch)) {
            if (expectOperand) { cout<<"Operator '"<<ch<<"' without left operand\n"; return; }
            expectOperand = true; i++;
        }
        else if (ch=='=') { 
            if (i==0) { 
                cout<<"Syntax Error: Expression cannot start with '='\n"; 
                return; 
            }
            i++; 
            expectOperand = true; 
        }
        else if (ch==';') { i++; }
        else { cout<<"Invalid character: "<<ch<<"\n"; return; }
    }

    if (expectOperand) cout<<"Expression ends unexpectedly after operator\n";
    else cout<<"No errors found ✅\n";
}

int main() {
    string expr;
    cout << "Enter expression: ";
    getline(cin, expr);
    analyzeExpression(expr);
    return 0;
}
