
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

    int expectedSeq = 0;

    // Select a frame to lose for demonstration.
    int dropSeq;

    cout << "Enter frame number to drop (-1 for none): ";
    cin >> dropSeq;

    bool dropped = false;

    cout << "\nReceiver is waiting for frames...\n";

    char buffer[1024];

    while (true) {

        socklen_t clientSize = sizeof(client);

        int bytes = recvfrom(
            sock, buffer, sizeof(buffer) - 1, 0,
            (sockaddr*)&client, &clientSize
        );

        if (bytes <= 0)
            continue;

        buffer[bytes] = '\0';

        string message = buffer;

        if (message == "END") {
            cout << "\nTransmission completed!\n";
            break;
        }

        // Extract sequence number and data.
        size_t first = message.find('|');
        size_t second = message.find('|', first + 1);

        if (first == string::npos || second == string::npos)
            continue;

        int seq = stoi(message.substr(first + 1,
                                      second - first - 1));

        string data = message.substr(second + 1);

        cout << "\nReceived Frame: " << seq;
        cout << "\nData: " << data << endl;

        // Simulate loss of one selected frame.
        if (seq == dropSeq && !dropped) {
            cout << "Frame " << seq << " lost (simulated)!\n";
            dropped = true;
            continue;
        }

        if (seq == expectedSeq) {

            cout << "Frame accepted!\n";
            expectedSeq++;

        }
        else {

            cout << "Out of order frame. Discarded!\n";

        }

        // Send cumulative ACK.
        string ack = "ACK|" + to_string(expectedSeq);

        sendto(
            sock, ack.c_str(), ack.length(), 0,
            (sockaddr*)&client, clientSize
        );

        cout << "Sending " << ack << endl;
    }

    close(sock);

    return 0;
}
