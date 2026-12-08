
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <thread>
#include <atomic>

using namespace std;

#define PORT 5050

atomic<bool> running(true);

void receiveMessages(int sock)
{
    char buffer[1024];

    while (running)
    {
        fd_set readfds;
        FD_ZERO(&readfds);
        FD_SET(sock, &readfds);

        timeval timeout;
        timeout.tv_sec = 1;
        timeout.tv_usec = 0;

        int ready = select(sock + 1, &readfds, NULL, NULL, &timeout);

        if (ready < 0)
            break;

        if (ready == 0)
            continue;

        sockaddr_in sender;
        socklen_t senderSize = sizeof(sender);

        int bytes = recvfrom(
            sock, buffer, sizeof(buffer), 0,
            (sockaddr*)&sender, &senderSize
        );

        if (bytes < 0)
            break;

        string message(buffer, bytes);

        cout << "\nServer: " << message << endl;
        cout << "You: " << flush;
    }
}

int main()
{
    int sock;
    sockaddr_in server{};

    // Create UDP socket
    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    // Get server IP
    string serverIP;

    cout << "Enter Server IP Address: ";
    cin >> serverIP;
    cin.ignore();

    // Configure server
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);

    if (inet_pton(AF_INET, serverIP.c_str(), &server.sin_addr) != 1)
    {
        cout << "Invalid IP address.\n";
        close(sock);
        return 1;
    }

    // Send initial message
    string startMessage = "CHAT_START";

    sendto(sock, startMessage.c_str(), startMessage.length(), 0,
           (sockaddr*)&server, sizeof(server));

    cout << "\nConnected to UDP chat server!\n";
    cout << "Type /exit to leave the chat.\n";

    // Create receiving thread
    thread receiver(receiveMessages, sock);

    string message;

    // Send messages
    while (running)
    {
        cout << "You: ";

        if (!getline(cin, message))
            break;

        sendto(sock, message.c_str(), message.length(), 0,
               (sockaddr*)&server, sizeof(server));

        if (message == "/exit")
            break;
    }

    // Stop communication
    running = false;

    receiver.join();

    close(sock);

    cout << "UDP Chat closed.\n";

    return 0;
}
