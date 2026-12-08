
#include <iostream>
#include <cstring>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <thread>
#include <atomic>
#include <mutex>
#include <chrono>

using namespace std;

#define PORT 5050

atomic<bool> running(true);

sockaddr_in clientAddress{};
mutex addressLock;
bool clientKnown = false;

// Function to receive messages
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
            sock,
            buffer,
            sizeof(buffer),
            0,
            (sockaddr*)&sender,
            &senderSize
        );

        if (bytes < 0)
            break;

        string message(buffer, bytes);

        // Remember client's address
        {
            lock_guard<mutex> lock(addressLock);
            clientAddress = sender;
            clientKnown = true;
        }

        if (message == "CHAT_START")
        {
            cout << "\nClient connected: "
                 << inet_ntoa(sender.sin_addr) << endl;
            cout << "You: " << flush;
            continue;
        }

        cout << "\nClient: " << message << endl;

        if (message == "/exit")
            cout << "Client requested to leave.\n";

        cout << "You: " << flush;
    }
}

int main()
{
    int serverSocket;
    sockaddr_in server{};

    // Create UDP socket
    serverSocket = socket(AF_INET, SOCK_DGRAM, 0);

    if (serverSocket < 0)
    {
        perror("Socket creation failed");
        return 1;
    }

    // Configure server address
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    if (::bind(serverSocket, (sockaddr*)&server,
             sizeof(server)) < 0)
    {
        perror("Bind failed");
        close(serverSocket);
        return 1;
    }

    cout << "UDP Chat Server started on port 5000.\n";
    cout << "Waiting for client...\n";

    // Create receiving thread
    thread receiver(receiveMessages, serverSocket);

    // Wait for client's initial message
    while (running)
    {
        bool connected;

        {
            lock_guard<mutex> lock(addressLock);
            connected = clientKnown;
        }

        if (connected)
            break;

        this_thread::sleep_for(chrono::milliseconds(100));
    }

    string message;

    // Main thread sends messages
    while (running)
    {
        cout << "You: ";

        if (!getline(cin, message))
            break;

        sockaddr_in destination{};
        bool connected;

        {
            lock_guard<mutex> lock(addressLock);
            connected = clientKnown;
            destination = clientAddress;
        }

        if (!connected)
        {
            cout << "No client connected.\n";
            continue;
        }

        int result = sendto(
            serverSocket,
            message.c_str(),
            message.length(),
            0,
            (sockaddr*)&destination,
            sizeof(destination)
        );

        if (result < 0)
        {
            cout << "Message sending failed.\n";
            break;
        }

        if (message == "/exit")
            break;
    }

    // Stop communication
    running = false;

    receiver.join();

    close(serverSocket);

    cout << "UDP Chat Server closed.\n";

    return 0;
}
