
#include <iostream>
#include <winsock2.h>
#include <windows.h>
#include <string>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

SOCKET client;

DWORD WINAPI receiveMessages(LPVOID arg)
{
    char buffer[1024];

    while (true)
    {
        int n = recv(client, buffer, 1023, 0);

        if (n <= 0)
            break;

        buffer[n] = '\0';

        cout << "\nClient: " << buffer << endl;

        if (string(buffer) == "exit")
        {
            cout << "Other user disconnected!" << endl;
            ExitProcess(0);
        }

        cout << "You: ";
        cout.flush();
    }

    return 0;
}

int main()
{
    WSADATA wsa;
    SOCKET server;
    sockaddr_in addr;

    // Initialize Winsock
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create socket
    server = socket(AF_INET, SOCK_STREAM, 0);

    // Set server address
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    bind(server, (sockaddr*)&addr, sizeof(addr));

    // Listen for client
    listen(server, 1);

    cout << "Waiting for client..." << endl;

    // Accept connection
    client = accept(server, NULL, NULL);

    cout << "Client connected!" << endl;

    // Create receiving thread
    HANDLE t = CreateThread(
        NULL, 0, receiveMessages, NULL, 0, NULL
    );

    string msg;

    // Send messages
    while (true)
    {
        cout << "You: ";
        getline(cin, msg);

        send(client, msg.c_str(), msg.size(), 0);

        if (msg == "exit")
        {
            ExitProcess(0);
        }
    }

    return 0;
}
