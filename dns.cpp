
#include <iostream>
#include <cstring>
#include <arpa/inet.h>
#include <netdb.h>

using namespace std;

int main()
{
    char input[100];

    cout << "Enter URL or IP Address: ";
    cin >> input;

    struct in_addr addr;

    // IP to URL (Reverse DNS)
    if (inet_pton(AF_INET, input, &addr) == 1)
    {
        struct hostent *host = gethostbyaddr(
            &addr, sizeof(addr), AF_INET);

        if (host != NULL)
            cout << "Hostname: " << host->h_name << endl;
        else
            cout << "Hostname not found!" << endl;
    }

    // URL to IP (Forward DNS)
    else
    {
        struct hostent *host = gethostbyname(input);

        if (host != NULL)
        {
            cout << "IP Address: "
                 << inet_ntoa(
                    *(struct in_addr*)host->h_addr_list[0])
                 << endl;
        }
        else
            cout << "IP Address not found!" << endl;
    }

    return 0;
}
