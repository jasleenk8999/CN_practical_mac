#include <iostream>
using namespace std;

int main() {
    int bits[] = {1, 0, 1, 1, 0, 1};

    
    int level = 1;

    cout << "+V ";

    for (int b : bits) {
        cout << (b == 1 && level == 1 ? "__      " : "        ");
        if (b == 1)
            level = -level;
    }

    cout << "\n   ";

    level = 1;
    for (int b : bits) {
        cout << (b == 1 && level == 1 ? "  |     " : "        ");
        if (b == 1)
            level = -level;
    }

    cout << "\n0V ";

    for (int b : bits)
        cout << "--------";

    cout << "\n   ";

    level = 1;
    for (int b : bits) {
        cout << (b == 1 && level == -1 ? "  |     " : "        ");
        if (b == 1)
            level = -level;
    }

    cout << "\n-V ";

    level = 1;
    for (int b : bits) {
        cout << (b == 1 && level == -1 ? "__      " : "        ");
        if (b == 1)
            level = -level;
    }

    cout << "\n\n   ";

    for (int b : bits)
        cout << "  " << b << "     ";

    cout << endl;

    return 0;
}