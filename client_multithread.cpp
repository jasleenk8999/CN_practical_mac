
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

        cout << "\nServer: " << msg << endl;
    }
}

int main()
{
    int sock;
    struct sockaddr_in address;

    sock = socket(AF_INET, SOCK_STREAM, 0);

    address.sin_family = AF_INET;
    address.sin_port = htons(PORT);

    inet_pton(AF_INET, "127.0.0.1", &address.sin_addr);

    connect(sock, (struct sockaddr *)&address, sizeof(address));

    cout << "Connected to server!\n";

    thread t1(sendMsg, sock);
    thread t2(receiveMsg, sock);

    t1.join();
    shutdown(sock, SHUT_RDWR);
    t2.join();

    close(sock);

    return 0;
}
