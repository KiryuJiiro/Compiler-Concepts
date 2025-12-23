#include <iostream>
#include <vector>
#include <string>
using namespace std;

struct Symbol {
    string name;
    string dataType;
    string scope;
    int address;
};

class SymbolTable {
    vector<Symbol> table;

public:
    void insertSymbol() {
        Symbol sym;
        cout << "Input identifier name: ";
        cin >> sym.name;
        cout << "Input data type: ";
        cin >> sym.dataType;
        cout << "Input scope (local/global): ";
        cin >> sym.scope;
        cout << "Input address value: ";
        cin >> sym.address;

        for (auto &s : table) {
            if (s.name == sym.name && s.scope == sym.scope) {
                cout << "Message: identifier already exists in this scope.\n";
                return;
            }
        }

        table.push_back(sym);
        cout << "Message: identifier stored successfully.\n";
    }

    void modifySymbol() {
        string name, scope;
        cout << "Provide identifier name for modification: ";
        cin >> name;
        cout << "Provide scope: ";
        cin >> scope;

        for (auto &s : table) {
            if (s.name == name && s.scope == scope) {
                cout << "Provide new data type: ";
                cin >> s.dataType;
                cout << "Provide new address: ";
                cin >> s.address;
                cout << "Message: identifier updated.\n";
                return;
            }
        }
        cout << "Message: no matching identifier found.\n";
    }

    void deleteSymbol() {
        string name, scope;
        cout << "Provide identifier name to delete: ";
        cin >> name;
        cout << "Provide scope: ";
        cin >> scope;

        for (auto it = table.begin(); it != table.end(); ++it) {
            if (it->name == name && it->scope == scope) {
                table.erase(it);
                cout << "Message: identifier removed.\n";
                return;
            }
        }
        cout << "Message: identifier does not exist.\n";
    }

    void display() {
        if (table.empty()) {
            cout << "\nNotice: symbol table is currently empty.\n";
            return;
        }

        cout << "\n-------- SYMBOL TABLE CONTENT --------\n";
        cout << "Name\tType\t\tScope\tAddress\n";

        for (auto &s : table) {
            cout << s.name << "\t" << s.dataType << "\t\t"
                 << s.scope << "\t" << s.address << endl;
        }
    }
};

int main() {
    SymbolTable st;
    int choice;

    while (true) {
        cout << "\n--- SYMBOL TABLE OPTIONS ---\n";
        cout << "1. Insert new identifier\n";
        cout << "2. Modify existing identifier\n";
        cout << "3. Delete identifier\n";
        cout << "4. View symbol table\n";
        cout << "5. Exit program\n";
        cout << "Select option: ";
        cin >> choice;

        switch (choice) {
            case 1: st.insertSymbol(); break;
            case 2: st.modifySymbol(); break;
            case 3: st.deleteSymbol(); break;
            case 4: st.display(); break;
            case 5: cout << "Closing application...\n"; return 0;
            default: cout << "Invalid selection. Try again.\n";
        }
    }
}
