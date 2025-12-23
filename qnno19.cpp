#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Quadruple {
    string op;
    string arg1;
    string arg2;
    string result;
};

vector<Quadruple> quadList;
int nextInstr = 0;   // next instruction index

void backpatch(const vector<int> list, int target) {
    for (int i : list) {
        quadList[i].result = to_string(target);
    }
}

vector<int> merge(const vector<int> list1, const vector<int> list2) {
    vector<int> result = list1;
    result.insert(result.end(), list2.begin(), list2.end());
    return result;
}

int genQuad(string op, string arg1, string arg2, string result = "") {
    quadList.push_back({op, arg1, arg2, result});
    return nextInstr++;
}

struct BoolExpr {
    vector<int> trueList;
    vector<int> falseList;
};

BoolExpr relExpr(string a, string op, string b) {
    BoolExpr bexpr;

    int tInstr = genQuad("if" + op, a, b, "");
    bexpr.trueList.push_back(tInstr);

    int fInstr = genQuad("goto", "", "", "");
    bexpr.falseList.push_back(fInstr);

    return bexpr;
}

void exampleIfElse() {
    cout << "\n--- Demo: if (e < f) then g = 1 otherwise g = 2 ---\n";

    BoolExpr cond = relExpr("e", "<", "f");

    backpatch(cond.trueList, nextInstr);
    genQuad("=", "1", "", "g");

    int gotoEnd = genQuad("goto", "", "", "");

    backpatch(cond.falseList, nextInstr);
    genQuad("=", "2", "", "g");

    vector<int> endList = {gotoEnd};
    backpatch(endList, nextInstr);
}

void exampleWhile() {
    cout << "\n--- Demo: while (e != f) perform e = e + 1 ---\n";

    int beginLoop = nextInstr;

    BoolExpr cond = relExpr("e", "!=", "f");

    backpatch(cond.trueList, nextInstr);
    genQuad("+", "e", "1", "e");

    int gotoCond = genQuad("goto", "", "", "");
    quadList[gotoCond].result = to_string(beginLoop);

    backpatch(cond.falseList, nextInstr);
}

void displayQuads() {
    cout << "\n--- Generated Quadruple List ---\n";
    cout << "Idx\tOp\tArg1\tArg2\tRes\n";

    for (int i = 0; i < quadList.size(); i++) {
        cout << i << "\t"
             << quadList[i].op << "\t"
             << quadList[i].arg1 << "\t"
             << quadList[i].arg2 << "\t"
             << quadList[i].result << endl;
    }
}

int main() {
    exampleIfElse();
    exampleWhile();
    displayQuads();
    return 0;
}
