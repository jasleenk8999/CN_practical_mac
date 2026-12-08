
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

using namespace std;

#define PORT 5050

int main()
{
    cout << "Enter an ASCII character: ";

    string input;
    getline(cin, input);

    if (input.length() != 1)
    {
        cout << "Enter exactly one character" << endl;
        return 0;
    }

    char ch = input[0];
    int ascii = (unsigned char)ch;

    if (ascii > 127)
    {
        cout << "Enter a valid ASCII character" << endl;
        return 0;
    }

    int m = 8;
    int r = 4;
    int n = m + r;

    int data[8];

    // Convert ASCII into 8 bits
    for (int i = 0; i < m; i++)
    {
        data[i] = (ascii >> (7 - i)) & 1;
    }

    int hamming[13] = {0};

    int j = 0;

    // Insert data bits into non-parity positions
    for (int i = 1; i <= n; i++)
    {
        if ((i & (i - 1)) != 0)
        {
            hamming[i] = data[j];
            j++;
        }
    }

    // Calculate parity bits
    for (int i = 0; i < r; i++)
    {
        int pos = 1 << i;
        int parity = 0;

        for (int k = 1; k <= n; k++)
        {
            if ((pos & k) != 0)
            {
                parity ^= hamming[k];
            }
        }

        hamming[pos] = parity;
    }

    string codeword = "";

    for (int i = 1; i <= n; i++)
    {
        codeword += to_string(hamming[i]);
    }

    cout << "ASCII value: " << ascii << endl;

    cout << "Data bits: ";

    for (int i = 0; i < m; i++)
    {
        cout << data[i];
    }

    cout << endl;

    cout << "Hamming code: " << codeword << endl;

    int errorPos;

    cout << "Enter error position (0 for no error, 1-12 to flip): ";
    cin >> errorPos;

    if (errorPos < 0 || errorPos > 12)
    {
        cout << "Invalid error position" << endl;
        return 0;
    }

    // Introduce error
    if (errorPos != 0)
    {
        int bit = errorPos - 1;

        codeword[bit] = (codeword[bit] == '0') ? '1' : '0';

        cout << "Codeword with error: " << codeword << endl;
    }

    // Create TCP socket
    int sock = socket(AF_INET, SOCK_STREAM, 0);

    if (sock < 0)
    {
        cout << "Socket creation failed" << endl;
        return 1;
    }

    sockaddr_in server{};

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to server
    if (connect(sock, (struct sockaddr*)&server, sizeof(server)) < 0)
    {
        cout << "Connection failed" << endl;
        close(sock);
        return 1;
    }

    // Send codeword
    string message = codeword + "\n";

    send(sock, message.c_str(), message.length(), 0);

    cout << "Codeword sent to server" << endl;

    // Receive server response
    char buffer[1024] = {0};

    int bytes = recv(sock, buffer, sizeof(buffer) - 1, 0);

    if (bytes > 0)
    {
        buffer[bytes] = '\0';
        cout << "Server response: " << buffer << endl;
    }

    close(sock);

    return 0;
}
