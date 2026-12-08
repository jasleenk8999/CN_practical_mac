#include <iostream>
using namespace std;

int main() {
    int bits[] = {1, 0, 1, 1, 0, 1};
    int level = -1;

    cout << "+V ";

    for (int b : bits) {
        if (b == 1)
            level = -level;

        cout << (level == 1 ? "____    " : "        ");
    }
    cout << "\n   ";
    cout << "\n0V ";

    for (int b : bits)
        cout << "--------";

    cout << "\n-V ";

    level = -1;

    for (int b : bits) {
        if (b == 1)
            level = -level;

        cout << (level == -1 ? "____    " : "        ");
    }

    cout << "\n\n   ";

    for (int b : bits)
        cout << "  " << b << "     ";

    cout << endl;

    return 0;
}