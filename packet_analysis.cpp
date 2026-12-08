
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

using namespace std;

#define PORT 5050

int main()
{
    int sock;
    sockaddr_in server;

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    cout << "PACKET ANALYSIS USING SOCKETS\n";
    cout << "==============================\n";

    // TCP PACKET
    sock = socket(AF_INET, SOCK_STREAM, 0);

    if (connect(sock, (sockaddr*)&server, sizeof(server)) == 0)
    {
        send(sock, "TCP DATA", 8, 0);
        cout << "TCP packet sent successfully.\n";
    }
    else
    {
        cout << "TCP connection failed.\n";
    }

    close(sock);

    // UDP PACKET
    sock = socket(AF_INET, SOCK_DGRAM, 0);

    sendto(sock, "UDP DATA", 8, 0,
           (sockaddr*)&server, sizeof(server));

    cout << "UDP packet sent successfully.\n";

    close(sock);

    cout << "\nPacket transmission completed.\n";

    return 0;
}
