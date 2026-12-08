#include <iostream>
using namespace std;

int main() {
    int bits[] = {1, 0, 1, 1, 0, 1};
    bool up = true;

    cout << "+V ";

    for (int b : bits) {
        cout << (b == 1 && up ? "____    " : "        ");
        if (b == 1)
            up = !up;
    }

    cout << "\n   ";

    up = true;
    for (int b : bits) {
        cout << (b == 1 && up ? "    |   " : "        ");
        if (b == 1)
            up = !up;
    }

    cout << "\n0V ";

    for (int b : bits)
        cout << "--------";

    cout << "\n   ";

    up = true;
    for (int b : bits) {
        cout << (b == 1 && !up ? "    |   " : "        ");
        if (b == 1)
            up = !up;
    }

    cout << "\n-V ";

    up = true;
    for (int b : bits) {
        cout << (b == 1 && !up ? "____    " : "        ");
        if (b == 1)
            up = !up;
    }

    cout << "\n\n   ";

    for (int b : bits)
        cout << "  " << b << "     ";

    cout << endl;

    return 0;
}