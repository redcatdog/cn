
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

        cout << "\nServer: " << buffer << endl;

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
    sockaddr_in addr;

    // Initialize Winsock
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create socket
    client = socket(AF_INET, SOCK_STREAM, 0);

    // Set server address
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    cout << "Connecting to server..." << endl;

    // Connect to server
    if (connect(client, (sockaddr*)&addr, sizeof(addr)) == SOCKET_ERROR)
    {
        cout << "Connection failed!" << endl;
        closesocket(client);
        WSACleanup();
        return 1;
    }

    cout << "Connected to server!" << endl;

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

