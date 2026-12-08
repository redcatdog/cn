
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

SOCKET sock;
sockaddr_in clientAddr;
int addrLen = sizeof(clientAddr);
bool clientKnown = false;

DWORD WINAPI receiveMessages(LPVOID arg)
{
    char buffer[1024];

    while (true)
    {
        int n = recvfrom(sock, buffer, 1023, 0,
              (sockaddr*)&clientAddr, &addrLen);

        if (n == SOCKET_ERROR)
            break;

        buffer[n] = '\0';
        clientKnown = true;

        if (string(buffer) == "exit")
        {
            cout << "\nClient disconnected!" << endl;
            ExitProcess(0);
        }

        cout << "\nClient: " << buffer << endl;
    }

    return 0;
}

int main()
{
    WSADATA wsa;
    sockaddr_in serverAddr;

    WSAStartup(MAKEWORD(2,2), &wsa);

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (sockaddr*)&serverAddr,
         sizeof(serverAddr));

    cout << "UDP Chat Server Started!" << endl;

    HANDLE t1 = CreateThread(NULL, 0,
                 receiveMessages, NULL, 0, NULL);

    string msg;

    while (true)
    {
        getline(cin, msg);

        if (!clientKnown)
        {
            cout << "Wait for client message first!" << endl;
            continue;
        }

        sendto(sock, msg.c_str(), msg.size(), 0,
               (sockaddr*)&clientAddr, addrLen);

        if (msg == "exit")
            ExitProcess(0);
    }

    return 0;
}

