
#include <iostream>
#include <unistd.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

#define PORT 7000
#define N 8

void sender()
{
    int s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(PORT);
    a.sin_addr.s_addr = inet_addr("127.0.0.1");

    timeval t{2, 0};
    setsockopt(s, SOL_SOCKET, SO_RCVTIMEO, &t, sizeof(t));

    int seq = 0;

    cout << "Sender started\n";

    for (int i = 0; i < N; i++)
    {
        while (true)
        {
            sendto(s, &seq, sizeof(seq), 0,
                   (sockaddr*)&a, sizeof(a));

            cout << "Sent Frame " << i
                 << " (Seq=" << seq << ")\n";

            int ack;
            int n = recvfrom(s, &ack, sizeof(ack), 0, NULL, NULL);

            if (n > 0 && ack == seq)
            {
                cout << "ACK received: " << ack << "\n\n";
                seq = 1 - seq;
                break;
            }

            cout << "Timeout! Resending Frame " << i << "\n";
        }
    }

    cout << "All frames sent!\n";
    close(s);
}

void receiver()
{
    int s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(PORT);
    a.sin_addr.s_addr = INADDR_ANY;

if (::bind(s, (sockaddr*)&a, sizeof(a)) < 0)
{
    cout << "Port already in use!\n";
    close(s);
    return;
}

    int expected = 0;

    cout << "Receiver started\n";

    for (int i = 0; i < N; )
    {
        int frame;
        sockaddr_in client;
        socklen_t len = sizeof(client);

        int n = recvfrom(s, &frame, sizeof(frame), 0,
                         (sockaddr*)&client, &len);

        if (n <= 0)
            continue;

        cout << "Received Frame (Seq=" << frame << ")\n";

        if (frame == expected)
        {
            cout << "Frame accepted\n";
            expected = 1 - expected;
            i++;
        }
        else
        {
            cout << "Duplicate Frame discarded\n";
        }

        int ack = 1 - expected;

        sendto(s, &ack, sizeof(ack), 0,
               (sockaddr*)&client, len);

        cout << "Sent ACK " << ack << "\n\n";
    }

    cout << "All frames received!\n";
    close(s);
}

int main()
{
    int ch;

    cout << "ONE BIT ARQ (STOP AND WAIT)\n";
    cout << "1. Sender\n2. Receiver\n";
    cout << "Enter choice: ";
    cin >> ch;

    if (ch == 1)
        sender();
    else if (ch == 2)
        receiver();
    else
        cout << "Invalid choice\n";

    return 0;
}
