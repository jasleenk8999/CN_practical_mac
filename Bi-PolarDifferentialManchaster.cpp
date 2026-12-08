#include <iostream>
using namespace std;

int main() {
    int bits[] = {1, 0, 1, 1, 0, 1};

    cout << "+V ";

    for (int i = 0; i < 6; i++)
        cout << (i == 0 ? "    ____" : (bits[i] == 1 ? "____    " : "________"));

    cout << "\n   ";

    for (int i = 0; i < 6; i++)
        cout << (i == 0 || bits[i] == 1 ? "    |   " : "        ");

    cout << "\n0V ";

    for (int i = 0; i < 6; i++)
        cout << "--------";

    cout << "\n   ";

    for (int i = 0; i < 6; i++)
        cout << (i == 0 || bits[i] == 1 ? "    |   " : "        ");

    cout << "\n-V ";

    for (int i = 0; i < 6; i++)
        cout << (i == 0 ? "____    " : (bits[i] == 1 ? "    ____" : "        "));

    cout << "\n\n   ";

    for (int b : bits)
        cout << "  " << b << "     ";

    cout << endl;

    return 0;
}