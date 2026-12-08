
#include <iostream>
#include <string>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
using namespace std;

#define PORT 5050

int main() {

    int sock = socket(AF_INET, SOCK_DGRAM, 0);

    // Set timeout of 3 seconds
    timeval timeout{};
    timeout.tv_sec = 3;
    timeout.tv_usec = 0;

    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,
        &timeout, sizeof(timeout));

    sockaddr_in receiver{};

    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(PORT);

    string ip;

    cout << "Enter receiver IP address: ";
    cin >> ip;

    receiver.sin_addr.s_addr = inet_addr(ip.c_str());

    int n;

    cout << "Enter number of frames: ";
    cin >> n;

    int seq = 0;

    cin.ignore();

    for (int i = 1; i <= n; i++) {

        string data;

        cout << "\nEnter data for Frame " << i << ": ";
        getline(cin, data);

        string message = to_string(seq) + data;

        int attempts = 0;
        bool acknowledged = false;

        while (attempts < 5 && !acknowledged) {

            cout << "\nSending Frame " << seq << endl;

            sendto(sock, message.c_str(), message.length(), 0,
                (sockaddr*)&receiver, sizeof(receiver));

            char buffer[100];

            sockaddr_in server{};
            socklen_t serverSize = sizeof(server);

            int bytes = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
                (sockaddr*)&server, &serverSize);

            if (bytes < 0) {

                cout << "Timeout! ACK not received.\n";
                cout << "Retransmitting Frame " << seq << endl;

                attempts++;
            }
            else {

                buffer[bytes] = '\0';

                string ack = buffer;

                cout << "Received: " << ack << endl;

                if (ack == "ACK" + to_string(1 - seq)) {

                    cout << "Frame transmitted successfully!\n";
                    acknowledged = true;
                }
                else {

                    cout << "Incorrect ACK received. Retrying...\n";
                    attempts++;
                }
            }
        }

        if (!acknowledged) {

            cout << "Maximum retries reached. Transmission failed!\n";

            close(sock);
            return 1;
        }

        // Change sequence number after receiving correct ACK
        seq = 1 - seq;
    }

    string endMessage = "END";

    sendto(sock, endMessage.c_str(), endMessage.length(), 0,
        (sockaddr*)&receiver, sizeof(receiver));

    cout << "\nAll frames transmitted successfully!\n";

    close(sock);

    return 0;
}
