#include <iostream>
#include <string>
#include <winsock2.h>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

// g++ receiver.cpp -o receiver.exe -lws2_32

// Modulo-2 division
string divide(string data, string generator) {
    int n = data.length();
    int m = generator.length();

    for (int i = 0; i <= n - m; i++) {
        if (data[i] == '1') {
            for (int j = 0; j < m; j++) {
                data[i + j] =
                    (data[i + j] == generator[j]) ? '0' : '1';
            }
        }
    }

    return data.substr(n - m + 1);
}

// Send message
void sendMessage(SOCKET sock, string msg) {
    msg += '\n';
    int total = 0;

    while (total < (int)msg.length()) {
        int n = send(sock, msg.c_str() + total,
                     msg.length() - total, 0);

        if (n <= 0)
            return;

        total += n;
    }
}

// Receive message
string receiveMessage(SOCKET sock) {
    string msg;
    char ch;

    while (recv(sock, &ch, 1, 0) > 0) {
        if (ch == '\n')
            return msg;

        msg += ch;
    }

    return "";
}

int main() {
    WSADATA wsa;
    SOCKET server, client;
    sockaddr_in addr = {};

    // Initialize Winsock
    WSAStartup(MAKEWORD(2,2), &wsa);

    // Create socket
    server = socket(AF_INET, SOCK_STREAM, 0);

    // Configure server address
    addr.sin_family = AF_INET;
    addr.sin_port = htons(9091);
    addr.sin_addr.s_addr = INADDR_ANY;

    // Bind socket
    bind(server, (sockaddr*)&addr, sizeof(addr));

    // Listen for connection
    listen(server, 1);

    cout << "Waiting for sender..." << endl;

    // Accept connection
    client = accept(server, NULL, NULL);

    cout << "Sender connected!" << endl;

    // CRC implementation
    string generator = "1011";

    while (true) {

        // Receive codeword
        string received = receiveMessage(client);

        if (received.empty())
            break;

        cout << "Received codeword: " << received << endl;

        // Calculate remainder
        string remainder = divide(received, generator);

        cout << "CRC remainder: " << remainder << endl;

        if (remainder == "000") {

            cout << "No error detected!" << endl;

            string data = received.substr(
                0, received.length() - generator.length() + 1
            );

            cout << "Original data: " << data << endl;

            sendMessage(client, "ACK");

            cout << "ACK sent!" << endl;

            break;
        }
        else {
            cout << "Error detected!" << endl;

            sendMessage(client, "NAK");

            cout << "NAK sent!" << endl;
            cout << "Waiting for retransmission..." << endl;
        }
    }

    // Close sockets
    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}