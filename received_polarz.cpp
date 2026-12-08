#include <iostream>
using namespace std;

int main() {
    int bits[] = {1, 0, 1, 1, 0, 1};

    cout << "+V ";

    for (int b : bits)
        cout << (b == 1 ? "____    " : "        ");

    cout << "\n   ";

    for (int b : bits)
        cout << (b == 1 ? "    |   " : "        ");

    cout << "\n0  ";

    for (int b : bits)
        cout << "________";

    cout << "\n   ";

    for (int b : bits)
        cout << (b == 0 ? "    |   " : "        ");

    cout << "\n-V ";

    for (int b : bits)
        cout << (b == 0 ? "____    " : "        ");

    cout << "\n\n   ";

    for (int b : bits)
        cout << "  " << b << "     ";

    cout << "\n";

    return 0;
}