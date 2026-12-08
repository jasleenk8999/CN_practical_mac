
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <thread>

using namespace std;

#define PORT 8080

void sendMsg(int sock)
{
    char msg[1024];

    while (true)
    {
        cin.getline(msg, 1024);

        if (strcmp(msg, "exit") == 0)
            break;

        send(sock, msg, strlen(msg), 0);
    }
}

void receiveMsg(int sock)
{
    char msg[1024];

    while (true)
    {
        memset(msg, 0, sizeof(msg));

        int n = recv(sock, msg, sizeof(msg) - 1, 0);

        if (n <= 0)
            break;

        cout << "\nClient: " << msg << endl;
    }
}

int main()
{
    int serverSock, clientSock;
    struct sockaddr_in address;

    serverSock = socket(AF_INET, SOCK_STREAM, 0);

    if (serverSock < 0)
    {
        perror("Socket failed");
        return 1;
    }

    int opt = 1;
    setsockopt(serverSock, SOL_SOCKET, SO_REUSEADDR, &opt, sizeof(opt));

    address.sin_family = AF_INET;
    address.sin_addr.s_addr = INADDR_ANY;
    address.sin_port = htons(PORT);

    if (::bind(serverSock, (struct sockaddr *)&address, sizeof(address)) < 0)
    {
        perror("Bind failed");
        return 1;
    }

    if (listen(serverSock, 1) < 0)
    {
        perror("Listen failed");
        return 1;
    }

    cout << "Waiting for client..." << endl;

    clientSock = accept(serverSock, NULL, NULL);

    if (clientSock < 0)
    {
        perror("Accept failed");
        return 1;
    }

    cout << "Client connected!" << endl;

    thread t1(sendMsg, clientSock);
    thread t2(receiveMsg, clientSock);

    t1.join();
    shutdown(clientSock, SHUT_RDWR);
    t2.join();

    close(clientSock);
    close(serverSock);

    return 0;
}
