
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>

using namespace std;

#define PORT 8080

int main()
{
    int tcp, udp, client;
    char buffer[1024];

    sockaddr_in server, address;
    socklen_t len = sizeof(address);

    memset(&server, 0, sizeof(server));

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    // TCP server
    tcp = socket(AF_INET, SOCK_STREAM, 0);

    int opt = 1;
    setsockopt(tcp, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    if (::bind(tcp, (struct sockaddr*)&server, sizeof(server)) == -1)
{
    perror("TCP bind failed");
    return 1;
}

    if (listen(tcp, 5) < 0)
    {
        perror("Listen failed");
        return 1;
    }

    // UDP server
    udp = socket(AF_INET, SOCK_DGRAM, 0);

    setsockopt(udp, SOL_SOCKET, SO_REUSEADDR,
               &opt, sizeof(opt));

    if (::bind(udp, (struct sockaddr*)&server, sizeof(server)) == -1)
{
    perror("UDP bind failed");
    return 1;
}

    cout << "Receiver waiting...\n";

    // Receive TCP
    client = accept(tcp, (sockaddr*)&address, &len);

    if (client < 0)
    {
        perror("Accept failed");
        return 1;
    }

    int n = recv(client, buffer, sizeof(buffer), 0);

    if (n > 0)
        cout << "TCP data received: "
             << string(buffer, n) << endl;

    close(client);
    close(tcp);

    // Receive UDP
    n = recvfrom(udp, buffer, sizeof(buffer), 0,
                 (sockaddr*)&address, &len);

    if (n > 0)
        cout << "UDP data received: "
             << string(buffer, n) << endl;

    close(udp);

    return 0;
}
