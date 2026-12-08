
#include <iostream>
#include <string>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{}, sender{};
    server.sin_family = AF_INET;
    server.sin_addr.s_addr = INADDR_ANY;
    server.sin_port = htons(8080);

    if (bind(sock, (sockaddr*)&server, sizeof(server)) == SOCKET_ERROR) {
        cout << "Bind failed: " << WSAGetLastError() << endl;
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "Receiver waiting on port 8080...\n";

    int expectedSequence = 0;
    bool dropFirstACK = true;

    while (true) {
        char buffer[1024];
        int senderLength = sizeof(sender);

        int bytes = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
                             (sockaddr*)&sender, &senderLength);

        if (bytes == SOCKET_ERROR) {
            cout << "Receive error: " << WSAGetLastError() << endl;
            break;
        }

        buffer[bytes] = '\0';
        string frame(buffer);

        if (frame == "END") {
            cout << "\nTransmission completed.\n";
            break;
        }

        if (frame.length() < 3 || frame[1] != '|') {
            cout << "Invalid frame received.\n";
            continue;
        }

        int receivedSequence = frame[0] - '0';
        string payload = frame.substr(2);

        cout << "\nFrame received: " << frame << endl;

        if (receivedSequence == expectedSequence) {
            cout << "New frame accepted: " << payload << endl;

            expectedSequence = 1 - expectedSequence;
        }
        else {
            cout << "Duplicate frame detected. Not delivered again.\n";
        }

        // ACK contains the next expected sequence number
        string ack = "ACK|" + to_string(expectedSequence);

        // Intentionally lose the first ACK for demonstration
        if (dropFirstACK && receivedSequence == 0) {
            cout << "Simulating lost ACK: " << ack << endl;
            dropFirstACK = false;
            continue;
        }

        sendto(sock, ack.c_str(), (int)ack.length(), 0,
               (sockaddr*)&sender, senderLength);

        cout << "Sending " << ack << endl;
    }

    closesocket(sock);
    WSACleanup();

    return 0;
}
