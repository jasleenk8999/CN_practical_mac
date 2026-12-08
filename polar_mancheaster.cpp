#include <iostream>
using namespace std;

int main() {
    int bits[] = {1, 0, 1, 1, 0, 1};

    cout << "+V ";

    for (int b : bits)
        cout << (b == 0 ? "____    " : "    ____");

    cout << "\n   ";

    for (int b : bits)
        cout << "    |   ";

    cout << "\n0V ";

    for (int b : bits)
        cout << "--------";

    cout << "\n   ";

    for (int b : bits)
        cout << "    |   ";

    cout << "\n-V ";

    for (int b : bits)
        cout << (b == 0 ? "    ____" : "____    ");

    cout << "\n\n   ";

    for (int b : bits)
        cout << "  " << b << "     ";

    cout << endl;

    return 0;
}