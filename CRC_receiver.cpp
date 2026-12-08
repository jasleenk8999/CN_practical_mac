
#include <iostream>
#include <string>
#include <sys/socket.h>
#include <netinet/in.h>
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
    int serverSocket = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSocket < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    int opt = 1;
    setsockopt(serverSocket, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    sockaddr_in serverAddr{};

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(PORT);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    if (::bind(serverSocket, (sockaddr*)&serverAddr, sizeof(serverAddr)) < 0)
    {
        perror("Bind failed");
        close(serverSocket);
        return 1;
    }

    if (listen(serverSocket, 5) < 0)
    {
        perror("Listen failed");
        close(serverSocket);
        return 1;
    }

    cout << "Server waiting for client..." << endl;

    int clientSocket = accept(serverSocket, NULL, NULL);

    if (clientSocket < 0)
    {
        perror("Accept failed");
        close(serverSocket);
        return 1;
    }

    cout << "Client connected" << endl;

    char buffer[1024] = {0};

    int bytesReceived = recv(clientSocket, buffer, sizeof(buffer), 0);

    if (bytesReceived <= 0)
    {
        cout << "No data received" << endl;
        close(clientSocket);
        close(serverSocket);
        return 0;
    }

    string received(buffer, bytesReceived);

    if (received.length() != 16)
    {
        string msg = "Invalid codeword length";
        send(clientSocket, msg.c_str(), msg.length(), 0);
        close(clientSocket);
        close(serverSocket);
        return 0;
    }

    for (int i = 0; i < received.length(); i++)
    {
        if (received[i] != '0' && received[i] != '1')
        {
            string msg = "Invalid codeword";
            send(clientSocket, msg.c_str(), msg.length(), 0);
            close(clientSocket);
            close(serverSocket);
            return 0;
        }
    }

    string generator = "100000111";

    cout << "Received codeword: " << received << endl;

    string remainder = calculateRemainder(received, generator);

    cout << "CRC remainder: " << remainder << endl;

    if (remainder == "00000000")
    {
        cout << "No error detected" << endl;

        string dataBits = received.substr(0, 8);

        int ascii = stoi(dataBits, nullptr, 2);

        char ch = (char)ascii;

        cout << "Recovered data bits: " << dataBits << endl;
        cout << "ASCII value: " << ascii << endl;
        cout << "Recovered character: " << ch << endl;

        string msg = "CRC verification successful. Received: ";
        msg += ch;

        send(clientSocket, msg.c_str(), msg.length(), 0);
    }
    else
    {
        cout << "Error detected in received data" << endl;

        string msg = "CRC verification failed. Error detected";

        send(clientSocket, msg.c_str(), msg.length(), 0);
    }

    close(clientSocket);
    close(serverSocket);

    return 0;
}
