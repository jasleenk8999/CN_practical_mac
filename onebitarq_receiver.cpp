
#include <iostream>
#include <string>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

#define PORT 5050

int main() {

    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{}, client{};

    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = INADDR_ANY;

    if (::bind(sock, (sockaddr*)&server, sizeof(server)) < 0) {
    perror("Bind failed");
    return 1;
}

    cout << "Receiver is waiting for frames...\n";

    int expectedSeq = 0;
    char buffer[100];

    while (true) {

        socklen_t clientSize = sizeof(client);

        int bytes = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
            (sockaddr*)&client, &clientSize);

        if (bytes <= 0)
            continue;

        buffer[bytes] = '\0';

        string message = buffer;

        if (message == "END") {
            cout << "Transmission completed!\n";
            break;
        }

        int seq = message[0] - '0';
        string data = message.substr(1);

        cout << "\nReceived Frame: " << seq;
        cout << "\nData: " << data << endl;

        if (seq == expectedSeq) {
            cout << "New frame accepted!\n";
            expectedSeq = 1 - expectedSeq;
        }
        else {
            cout << "Duplicate frame received!\n";
        }

        int ack = expectedSeq;

        string ackMessage = "ACK" + to_string(ack);

        sendto(sock, ackMessage.c_str(), ackMessage.length(), 0,
            (sockaddr*)&client, clientSize);

        cout << "Sending " << ackMessage << endl;
    }

    close(sock);

    return 0;
}
