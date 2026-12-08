#include <iostream>
#include <fstream>
#include <string>
#include <algorithm>
#include <sys/socket.h>
#include <arpa/inet.h>
#include <unistd.h>

using namespace std;

#define PORT 5050
#define BUFFER_SIZE 1024

void sendMsg(int s, string msg)
{
    msg += "\n";
    send(s, msg.c_str(), msg.size(), 0);
}

string receiveMsg(int s)
{
    string msg;
    char ch;

    while (recv(s, &ch, 1, 0) > 0 && ch != '\n')
        msg += ch;

    return msg;
}

void hello(int s)
{
    string msg;
    cout << "Enter message: ";
    cin.ignore();
    getline(cin, msg);

    sendMsg(s, msg);
    cout << receiveMsg(s) << endl;
}

void fileTransfer(int s)
{
    string name;
    cout << "Enter filename: ";
    cin >> name;

    sendMsg(s, name);

    string response = receiveMsg(s);

    if (response == "ERROR")
    {
        cout << "File not found!\n";
        return;
    }

    int size = stoi(response);
    ofstream file("received_" + name, ios::binary);
    char buffer[BUFFER_SIZE];

    while (size > 0)
    {
        int n = recv(s, buffer, min(size, BUFFER_SIZE), 0);

        if (n <= 0)
        {
            cout << "Transfer failed!\n";
            return;
        }

        file.write(buffer, n);
        size -= n;
    }

    file.close();
    cout << "File received successfully!\n";
}

void arithmetic(int s)
{
    string exp;
    cout << "Enter expression (10 + 5): ";
    cin.ignore();
    getline(cin, exp);

    sendMsg(s, exp);
    cout << receiveMsg(s) << endl;
}

void trigonometry(int s)
{
    string req;
    cout << "Enter function and angle (sin 30): ";
    cin.ignore();
    getline(cin, req);

    sendMsg(s, req);
    cout << receiveMsg(s) << endl;
}

int main()
{
    int s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in server{};

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    if (connect(s, (sockaddr*)&server, sizeof(server)) < 0)
    {
        cout << "Connection failed!\n";
        close(s);
        return 1;
    }

    cout << "Connected to server!\n";

    int choice;

    while (true)
    {
        cout << "\n1. Hello\n2. File Transfer\n3. Arithmetic\n4. Trigonometry\n5. Exit\n";
        cout << "Enter choice: ";
        cin >> choice;

        sendMsg(s, to_string(choice));

        if (choice == 1)
            hello(s);
        else if (choice == 2)
            fileTransfer(s);
        else if (choice == 3)
            arithmetic(s);
        else if (choice == 4)
            trigonometry(s);
        else if (choice == 5)
            break;
        else
            cout << receiveMsg(s) << endl;
    }

    close(s);
    return 0;
}