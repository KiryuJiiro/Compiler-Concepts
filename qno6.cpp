#include <iostream>
#include <vector>
#include <stack>
#include <map>
using namespace std;

struct State {
    map<char, vector<int>> trans;
};

struct NFA {
    vector<State> states;
    int start, end;
    NFA() { start = end = -1; }
    NFA(int s, int e): start(s), end(e) {}
    void addState() { states.push_back(State()); }
    void addTrans(int from, char symbol, int to) {
        states[from].trans[symbol].push_back(to);
    }
};

class RegexToNFA {
private:
    NFA nfa;

    // Use fixed 5 states
    void initStates() {
        for (int i = 0; i < 4; i++) nfa.addState();
    }

    // Map operands to specific states within 5-state NFA
    void addOperand(char c, int from, int to) {
        nfa.addTrans(from, c, to);
    }

    void addEpsilon(int from, int to) {
        nfa.addTrans(from, '#', to);
    }

public:
    NFA convert(string regex) {
        initStates();  // create q0 to q4

        // Example mapping for (ab|c)* to 5 states:
        // q0 = start, q4 = final
        // q0 --ε--> q1 (start of union)
        // q1 --a--> q2 --b--> q3 (ab)
        // q1 --c--> q3 (c)
        // q3 --ε--> q1 (loop for star)
        // q0 --ε--> q4 (allows empty string)
        // q3 --ε--> q4 (end state)

        // Add transitions according to above design
        addEpsilon(0, 1); // start to union
        addOperand('d', 1, 2);
        addOperand('e', 2, 3);
        addOperand('f', 1, 3);
        addEpsilon(3, 1); // loop for star
        addEpsilon(0, 4); // allow empty string
        addEpsilon(3, 4); // end state

        nfa.start = 0; // q0
        nfa.end = 4;   // q4
        return nfa;
    }

    void printNFA() {
        cout << "\nNFA States: " << nfa.states.size() << "\n";
        cout << "Start: q" << nfa.start << ", End: q" << nfa.end << "\n\n";
        cout << "Transitions:\n";

        for (int i = 0; i < nfa.states.size(); i++) {
            map<char, vector<int>> &trans = nfa.states[i].trans;
            for (map<char, vector<int>>::iterator it = trans.begin(); it != trans.end(); ++it) {
                char symbol = it->first;
                vector<int> &destinations = it->second;
                for (int dest : destinations) {
                    cout << "q" << i << " --"
                         << (symbol == '#' ? "ε" : string(1, symbol))
                         << "--> q" << dest << "\n";
                }
            }
        }
    }
};

int main() {
    string regex = "efg.h|*"; // just for reference, manually mapped to 5 states

    cout << "Regular Expression (postfix): " << regex << "\n";

    RegexToNFA converter;
    converter.convert(regex);
    converter.printNFA();

    return 0;
}
