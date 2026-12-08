
#include <iostream>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    int choice;
    char input[100];

    cout << "1. URL to IP Address";
    cout << "\n2. IP Address to URL";
    cout << "\nEnter choice: ";
    cin >> choice;

    cout << "Enter URL or IP: ";
    cin >> input;

    if (choice == 1)
    {
        // Forward DNS Lookup
        hostent *host = gethostbyname(input);

        if (host != NULL)
        {
            in_addr **address =
                (in_addr **)host->h_addr_list;

            cout << "IP Address: "
                 << inet_ntoa(*address[0]) << endl;
        }
        else
        {
            cout << "DNS lookup failed!";
        }
    }
    else if (choice == 2)
    {
        // Reverse DNS Lookup
        unsigned long ip = inet_addr(input);

        if (ip == INADDR_NONE)
        {
            cout << "Invalid IP address!";
        }
        else
        {
            hostent *host = gethostbyaddr(
                (char *)&ip, sizeof(ip), AF_INET);

            if (host != NULL)
                cout << "URL/Hostname: " << host->h_name;
            else
                cout << "Reverse lookup failed!";
        }
    }
    else
    {
        cout << "Invalid choice!";
    }

    WSACleanup();
    return 0;
}
