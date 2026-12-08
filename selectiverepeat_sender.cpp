
#include <iostream>
#include <string>
#include <vector>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
using namespace std;

#define PORT 5050

void sendFrame(
    int sock,
    sockaddr_in receiver,
    int seq,
    string data
) {

    string message = "DATA|" + to_string(seq) + "|" + data;

    sendto(
        sock, message.c_str(), message.length(), 0,
        (sockaddr*)&receiver, sizeof(receiver)
    );

    cout << "Sending Frame: " << seq
         << " | Data: " << data << endl;
}

int main() {

    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    // Set timeout to 3 seconds.
    timeval timeout{};
    timeout.tv_sec = 3;
    timeout.tv_usec = 0;

    setsockopt(
        sock, SOL_SOCKET, SO_RCVTIMEO,
        &timeout, sizeof(timeout)
    );

    sockaddr_in receiver{};

    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(PORT);

    string ip;

    cout << "Enter receiver IP address: ";
    cin >> ip;

    receiver.sin_addr.s_addr = inet_addr(ip.c_str());

    int n, windowSize;

    cout << "Enter number of frames: ";
    cin >> n;

    cout << "Enter window size: ";
    cin >> windowSize;

    if (n <= 0 || windowSize <= 0) {

        cout << "Invalid input!\n";

        close(sock);
        return 1;
    }

    vector<string> frames(n);
    vector<bool> acked(n, false);

    cin.ignore();

    for (int i = 0; i < n; i++) {

        cout << "Enter data for Frame " << i << ": ";
        getline(cin, frames[i]);

    }

    // Inform receiver about total frames and window size.
    string startMessage =
        "START|" + to_string(n) + "|" + to_string(windowSize);

    sendto(
        sock, startMessage.c_str(), startMessage.length(), 0,
        (sockaddr*)&receiver, sizeof(receiver)
    );

    char buffer[100];

    sockaddr_in server{};
    socklen_t serverSize = sizeof(server);

    int bytes = recvfrom(
        sock, buffer, sizeof(buffer) - 1, 0,
        (sockaddr*)&server, &serverSize
    );

    if (bytes < 0) {

        cout << "Receiver did not respond!\n";

        close(sock);
        return 1;
    }

    buffer[bytes] = '\0';

    if (string(buffer) != "READY") {

        cout << "Invalid response from receiver!\n";

        close(sock);
        return 1;
    }

    cout << "\nReceiver is ready!\n";

    int base = 0;
    int nextSeq = 0;

    int retries = 0;
    const int MAX_RETRIES = 10;

    while (base < n) {

        // Send new frames within the window.
        while (nextSeq < base + windowSize && nextSeq < n) {

            sendFrame(sock, receiver, nextSeq, frames[nextSeq]);

            nextSeq++;
        }

        sockaddr_in server{};
        socklen_t serverSize = sizeof(server);

        int bytes = recvfrom(
            sock, buffer, sizeof(buffer) - 1, 0,
            (sockaddr*)&server, &serverSize
        );

        if (bytes < 0) {

            cout << "\nTimeout! Waiting for ACKs.\n";
            cout << "Retransmitting only unacknowledged frames!\n\n";

            retries++;

            if (retries >= MAX_RETRIES) {

                cout << "Maximum retries reached. Transmission failed!\n";

                close(sock);
                return 1;
            }

            // Retransmit only frames without ACK.
            for (int i = base; i < nextSeq; i++) {

                if (!acked[i]) {

                    sendFrame(sock, receiver, i, frames[i]);

                }
            }

        }
        else {

            buffer[bytes] = '\0';

            string ack = buffer;

            cout << "\nReceived: " << ack << endl;

            size_t pos = ack.find('|');

            if (pos != string::npos && ack.substr(0, pos) == "ACK") {

                int ackNo = stoi(ack.substr(pos + 1));

                if (ackNo >= base && ackNo < nextSeq) {

                    if (!acked[ackNo]) {

                        acked[ackNo] = true;

                        cout << "Frame " << ackNo
                             << " acknowledged!\n";

                    }

                    // Slide window over consecutive ACKed frames.
                    while (base < n && acked[base]) {
                        base++;
                    }

                    retries = 0;

                    cout << "Current window base: "
                         << base << endl;

                }
                else {

                    cout << "Duplicate or invalid ACK!\n";

                }
            }
        }
    }

    string endMessage = "END";

    sendto(
        sock, endMessage.c_str(), endMessage.length(), 0,
        (sockaddr*)&receiver, sizeof(receiver)
    );

    cout << "\nAll frames transmitted successfully!\n";

    close(sock);

    return 0;
}
