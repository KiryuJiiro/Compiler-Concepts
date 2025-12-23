#include <iostream>
#include <string>
#include <vector>
#include <map>
#include <algorithm>
using namespace std;

char newNT = 'Z';

string findLCP(const string &s1, const string &s2) {
    string lcp = "";
    int n = min(s1.length(), s2.length());
    for (int i = 0; i < n; ++i) {
        if (s1[i] == s2[i]) lcp += s1[i];
        else break;
    }
    return lcp;
}

void printGrammar(const map<char, vector<string>> &grammar) {
    for (auto it = grammar.begin(); it != grammar.end(); ++it) {
        cout << it->first << " -> ";
        for (size_t i = 0; i < it->second.size(); ++i) {
            cout << (it->second[i].empty() ? "#" : it->second[i]);
            if (i != it->second.size() - 1) cout << " | ";
        }
        cout << endl;
    }
    cout << endl;
}

void eliminateLeftRecursion(map<char, vector<string>> &grammar) {
    map<char, vector<string>> newProds;

    for (auto it = grammar.begin(); it != grammar.end(); ++it) {
        char nt = it->first;
        vector<string> &prods = it->second;

        vector<string> alphas, betas;
        for (size_t i = 0; i < prods.size(); ++i) {
            if (!prods[i].empty() && prods[i][0] == nt)
                alphas.push_back(prods[i].substr(1));
            else
                betas.push_back(prods[i]);
        }

        if (!alphas.empty()) {
            char ntPrime = newNT--;
            prods.clear();

            for (size_t i = 0; i < betas.size(); ++i)
                prods.push_back(betas[i] + ntPrime);

            for (size_t i = 0; i < alphas.size(); ++i)
                newProds[ntPrime].push_back(alphas[i] + ntPrime);

            newProds[ntPrime].push_back("#");
        }
    }

    for (auto it = newProds.begin(); it != newProds.end(); ++it)
        grammar[it->first] = it->second;
}

void leftFactor(map<char, vector<string>> &grammar) {
    map<char, vector<string>> newGrammar;

    for (auto it = grammar.begin(); it != grammar.end(); ++it) {
        char nt = it->first;
        vector<string> prods = it->second;

        if (prods.size() <= 1) {
            newGrammar[nt] = prods;
            continue;
        }

        sort(prods.begin(), prods.end());

        for (size_t i = 0; i < prods.size();) {
            string lcp = prods[i];
            vector<string> group;
            group.push_back(prods[i]);

            size_t j = i + 1;
            while (j < prods.size()) {
                string temp = findLCP(lcp, prods[j]);
                if (temp.empty()) break;
                lcp = temp;
                group.push_back(prods[j]);
                j++;
            }

            if (group.size() > 1) {
                char ntPrime = newNT--;
                newGrammar[nt].push_back(lcp + ntPrime);

                for (size_t k = 0; k < group.size(); ++k) {
                    string rem = group[k].substr(lcp.length());
                    newGrammar[ntPrime].push_back(rem.empty() ? "#" : rem);
                }
            } else {
                newGrammar[nt].push_back(prods[i]);
            }
            i = j;
        }
    }

    grammar = newGrammar;
}

int main() {
    map<char, vector<string>> grammar;

    // 🔹 CHANGED GRAMMAR (different output)
    grammar['X'] = {"X+Y", "X-Y", "Z"};
    grammar['Z'] = {"Z*Y", "Y"};
    grammar['Y'] = {"(X)", "i"};

    cout << "Original Grammar:\n";
    printGrammar(grammar);

    eliminateLeftRecursion(grammar);
    cout << "After Eliminating Left Recursion:\n";
    printGrammar(grammar);

    leftFactor(grammar);
    cout << "After Left Factoring:\n";
    printGrammar(grammar);

    return 0;
}
