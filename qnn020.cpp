#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Statement {
    int id;
    string code;
};

struct BasicBlock {
    int id;
    vector<Statement> stmts;
    vector<int> successors;
};

bool isLeader(const Statement stmt, const vector<Statement> stmts, int index) {
    if (index == 0)
        return true;

    string prev = stmts[index - 1].code;
    if (prev.substr(0, 2) == "if" || prev.substr(0, 4) == "goto")
        return true;

    if (stmt.code.back() == ':')
        return true;

    return false;
}

vector<BasicBlock> generateBasicBlocks(const vector<Statement> stmts) {
    vector<BasicBlock> blocks;
    int blockID = 1;
    BasicBlock current;

    for (int i = 0; i < stmts.size(); i++) {
        if (isLeader(stmts[i], stmts, i)) {
            if (!current.stmts.empty()) {
                current.id = blockID++;
                blocks.push_back(current);
                current.stmts.clear();
            }
        }
        current.stmts.push_back(stmts[i]);
    }

    if (!current.stmts.empty()) {
        current.id = blockID++;
        blocks.push_back(current);
    }

    for (int i = 0; i < blocks.size(); i++) {
        string last = blocks[i].stmts.back().code;

        if (last.substr(0, 2) == "if") {
            if (i + 1 < blocks.size())
                blocks[i].successors.push_back(blocks[i + 1].id);

            size_t pos = last.find("goto");
            if (pos != string::npos) {
                string targetLabel = last.substr(pos + 5);
                for (auto &b : blocks) {
                    if (b.stmts[0].code == targetLabel + ":") {
                        blocks[i].successors.push_back(b.id);
                        break;
                    }
                }
            }
        }
        else if (last.substr(0, 4) == "goto") {
            string targetLabel = last.substr(5);
            for (auto &b : blocks) {
                if (b.stmts[0].code == targetLabel + ":") {
                    blocks[i].successors.push_back(b.id);
                    break;
                }
            }
        }
        else {
            if (i + 1 < blocks.size())
                blocks[i].successors.push_back(blocks[i + 1].id);
        }
    }

    return blocks;
}

void displayBlocks(const vector<BasicBlock> blocks) {
    cout << "\n--- Generated Basic Blocks ---\n";

    for (auto &b : blocks) {
        cout << "Block #" << b.id << ":\n";
        for (auto &s : b.stmts) {
            cout << "  " << s.code << endl;
        }

        cout << "  Next blocks: ";
        for (auto succ : b.successors)
            cout << "B" << succ << " ";
        cout << "\n\n";
    }
}

int main() {
    vector<Statement> stmts = {
        {1, "a = 0"},
        {2, "b = 10"},
        {3, "L1:"},
        {4, "if a >= b goto L2"},
        {5, "a = a + 1"},
        {6, "goto L1"},
        {7, "L2:"},
        {8, "c = a + b"}
    };

    vector<BasicBlock> blocks = generateBasicBlocks(stmts);
    displayBlocks(blocks);

    return 0;
}
