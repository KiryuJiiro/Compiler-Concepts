#include <iostream>
#include <string>
#include <vector>
using namespace std;

struct MemoryBlock {
    string name;
    string type;
    int size;
    int startAddr;
    int endAddr;
};

class StackMemory {
    vector<MemoryBlock> stack;
    int top;
    int maxSize;

public:
    StackMemory(int size) {
        maxSize = size;
        top = 0;
    }

    void allocateVariable() {
        MemoryBlock m;
        cout << "Enter variable identifier: ";
        cin >> m.name;
        cout << "Enter data type (int/float/char/double): ";
        cin >> m.type;

        if (m.type == "int") m.size = 4;
        else if (m.type == "float") m.size = 4;
        else if (m.type == "char") m.size = 1;
        else if (m.type == "double") m.size = 8;
        else {
            cout << "Invalid data type entered.\n";
            return;
        }

        if (top + m.size > maxSize) {
            cout << "Stack overflow: insufficient memory.\n";
            return;
        }

        m.startAddr = top;
        m.endAddr = top + m.size - 1;
        top += m.size;
        stack.push_back(m);

        cout << "Variable \"" << m.name << "\" stored at memory range ["
             << m.startAddr << " - " << m.endAddr << "]\n";
    }

    void allocateArray() {
        MemoryBlock m;
        int elements;

        cout << "Enter array identifier: ";
        cin >> m.name;
        cout << "Enter data type (int/float/char/double): ";
        cin >> m.type;
        cout << "Enter total elements: ";
        cin >> elements;

        if (m.type == "int") m.size = 4 * elements;
        else if (m.type == "float") m.size = 4 * elements;
        else if (m.type == "char") m.size = 1 * elements;
        else if (m.type == "double") m.size = 8 * elements;
        else {
            cout << "Invalid data type entered.\n";
            return;
        }

        if (top + m.size > maxSize) {
            cout << "Stack overflow: insufficient memory.\n";
            return;
        }

        m.startAddr = top;
        m.endAddr = top + m.size - 1;
        top += m.size;
        stack.push_back(m);

        cout << "Array \"" << m.name << "\" stored at memory range ["
             << m.startAddr << " - " << m.endAddr << "]\n";
    }

    void deallocate() {
        if (stack.empty()) {
            cout << "Stack is empty. No block to remove.\n";
            return;
        }

        MemoryBlock m = stack.back();
        stack.pop_back();
        top = m.startAddr;

        cout << "Released memory for \"" << m.name << "\" from ["
             << m.startAddr << " - " << m.endAddr << "]\n";
    }

    void display() {
        if (stack.empty()) {
            cout << "Memory stack currently has no allocations.\n";
            return;
        }

        cout << "\n---------- STACK MEMORY DETAILS ----------\n";
        cout << "Name\tType\tSize\tStart\tEnd\n\n";

        for (auto &m : stack) {
            cout << m.name << "\t" << m.type << "\t"
                 << m.size << "\t" << m.startAddr
                 << "\t" << m.endAddr << endl;
        }

        cout << "\nMemory used: " << top << " bytes out of "
             << maxSize << " bytes\n";
    }
};

int main() {
    int size;
    cout << "Enter stack memory size (bytes): ";
    cin >> size;

    StackMemory sm(size);
    int choice;

    while (true) {
        cout << "\n--- STACK MEMORY MENU ---\n";
        cout << "1. Allocate Variable\n";
        cout << "2. Allocate Array\n";
        cout << "3. Deallocate Last Entry\n";
        cout << "4. Show Memory Status\n";
        cout << "5. Exit Program\n";
        cout << "Choose an option: ";
        cin >> choice;

        switch (choice) {
            case 1: sm.allocateVariable(); break;
            case 2: sm.allocateArray(); break;
            case 3: sm.deallocate(); break;
            case 4: sm.display(); break;
            case 5: cout << "Program terminated.\n"; return 0;
            default: cout << "Invalid option selected.\n";
        }
    }
}
