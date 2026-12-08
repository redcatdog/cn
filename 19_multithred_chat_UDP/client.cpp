
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

SOCKET sock;
sockaddr_in serverAddr;

DWORD WINAPI receiveMessages(LPVOID arg)
{
    char buffer[1024];

    while (true)
    {
        int n = recvfrom(sock, buffer, 1023, 0,
                         NULL, NULL);

        if (n == SOCKET_ERROR)
            break;

        buffer[n] = '\0';

        if (string(buffer) == "exit")
        {
            cout << "\nServer disconnected!" << endl;
            ExitProcess(0);
        }

        cout << "\nServer: " << buffer << endl;
    }

    return 0;
}

int main()
{
    WSADATA wsa;
    sockaddr_in clientAddr;

    WSAStartup(MAKEWORD(2,2), &wsa);

    sock = socket(AF_INET, SOCK_DGRAM, 0);

    clientAddr.sin_family = AF_INET;
    clientAddr.sin_port = htons(8081);
    clientAddr.sin_addr.s_addr = INADDR_ANY;

    bind(sock, (sockaddr*)&clientAddr,
         sizeof(clientAddr));

    serverAddr.sin_family = AF_INET;
    serverAddr.sin_port = htons(8080);
    serverAddr.sin_addr.s_addr =
        inet_addr("127.0.0.1");

    cout << "UDP Chat Client Started!" << endl;

    HANDLE t1 = CreateThread(NULL, 0,
                 receiveMessages, NULL, 0, NULL);

    string msg;

    while (true)
    {
        getline(cin, msg);

        sendto(sock, msg.c_str(), msg.size(), 0,
               (sockaddr*)&serverAddr,
               sizeof(serverAddr));

        if (msg == "exit")
            ExitProcess(0);
    }

    return 0;
}
