
#include <iostream>
#include <string>
#include <sstream>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

using namespace std;

#define PORT 5050

string calculateRemainder(string bits, string generator)
{
    string data = bits;

    for (int i = 0; i <= data.length() - generator.length(); i++)
    {
        if (data[i] == '1')
        {
            for (int j = 0; j < generator.length(); j++)
            {
                data[i + j] =
                    (data[i + j] == generator[j]) ? '0' : '1';
            }
        }
    }

    return data.substr(data.length() - generator.length() + 1);
}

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

    string data = "";

    for (int i = 7; i >= 0; i--)
    {
        data += ((ascii >> i) & 1) ? '1' : '0';
    }

    string generator = "100000111";

    string appendedData = data + "00000000";

    string crc = calculateRemainder(appendedData, generator);

    string codeword = data + crc;

    cout << "ASCII value: " << ascii << endl;
    cout << "Data bits: " << data << endl;
    cout << "CRC remainder: " << crc << endl;
    cout << "Transmitted codeword: " << codeword << endl;

    cout << "Enter error position (0 for no error, 1-16 to flip): ";

    int errorPos;
    cin >> errorPos;

    if (errorPos < 0 || errorPos > 16)
    {
        cout << "Invalid error position" << endl;
        return 0;
    }

    if (errorPos != 0)
    {
        int bit = errorPos - 1;

        char current = codeword[bit];

        codeword[bit] = (current == '0') ? '1' : '0';

        cout << "Codeword with error: " << codeword << endl;
    }

    int clientSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (clientSocket < 0)
    {
        cout << "Socket creation failed" << endl;
        return 0;
    }

    sockaddr_in serverAddr{};

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(clientSocket, (struct sockaddr*)&serverAddr, sizeof(serverAddr)) < 0)
    {
        cout << "Connection failed" << endl;
        close(clientSocket);
        return 0;
    }

    send(clientSocket, codeword.c_str(), codeword.length(), 0);

    cout << "Codeword sent to server" << endl;

    char buffer[1024] = {0};

    int bytesReceived = recv(clientSocket, buffer, sizeof(buffer) - 1, 0);

    if (bytesReceived > 0)
    {
        buffer[bytesReceived] = '\0';
        cout << "Server response: " << buffer << endl;
    }

    close(clientSocket);

    return 0;
}
