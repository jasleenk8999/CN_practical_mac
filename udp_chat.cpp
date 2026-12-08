
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/select.h>
#include <thread>
#include <atomic>

using namespace std;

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
        timeout.tv_sec = 0;
        timeout.tv_usec = 500000;

        int ready = select(sock + 1, &readfds, NULL, NULL, &timeout);

        if (ready > 0)
        {
            int n = recvfrom(sock, buffer, sizeof(buffer) - 1,
                             0, NULL, NULL);

            if (n > 0)
            {
                buffer[n] = '\0';
                cout << "\nPeer: " << buffer << endl;
                cout << "You: " << flush;

                if (strcmp(buffer, "/exit") == 0)
                    running = false;
            }
        }
    }
}

int main()
{
    int sock;
    int myPort, peerPort;
    string peerIP;

    cout << "Enter your port: ";
    cin >> myPort;

    cout << "Enter peer IP: ";
    cin >> peerIP;

    cout << "Enter peer port: ";
    cin >> peerPort;

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    if (sock < 0)
    {
        cout << "Socket creation failed\n";
        return 1;
    }

    sockaddr_in myAddr{}, peerAddr{};

    myAddr.sin_family = AF_INET;
    myAddr.sin_port = htons(myPort);
    myAddr.sin_addr.s_addr = INADDR_ANY;

    if (::bind(sock, (struct sockaddr*)&myAddr, sizeof(myAddr)) == -1)
{
    cout << "Bind failed\n";
    close(sock);
    return 1;
}

    peerAddr.sin_family = AF_INET;
    peerAddr.sin_port = htons(peerPort);
    inet_pton(AF_INET, peerIP.c_str(), &peerAddr.sin_addr);

    cout << "\nUDP Chat Started!\n";
    cout << "Type /exit to leave.\n\n";

    thread receiver(receiveMessages, sock);

    string message;

    while (running)
    {
        cout << "You: ";
        if (!getline(cin >> ws, message))
            break;

        if (sendto(sock, message.c_str(), message.length(), 0,
                   (struct sockaddr*)&peerAddr, sizeof(peerAddr)) < 0)
        {
            cout << "Message sending failed\n";
        }

        if (message == "/exit")
        {
            running = false;
            break;
        }
    }

    running = false;
    receiver.join();

    close(sock);

    cout << "Chat ended.\n";

    return 0;
}
