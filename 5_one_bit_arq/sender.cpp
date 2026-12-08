
#include <iostream>
#include <string>
#include <winsock2.h>

#pragma comment(lib, "ws2_32.lib")
using namespace std;

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in receiver{};
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(8080);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Set 2-second timeout for ACK
    DWORD timeout = 2000;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    int sequence = 0;
    const int totalFrames = 4;

    for (int i = 1; i <= totalFrames; i++) {
        string payload = "Message " + to_string(i);
        string frame = to_string(sequence) + "|" + payload;

        bool acknowledged = false;

        cout << "\nSending Frame " << sequence
             << ": " << payload << endl;

        for (int attempt = 1; attempt <= 3; attempt++) {

            cout << "Transmission attempt: " << attempt << endl;

            sendto(sock, frame.c_str(), (int)frame.length(), 0,
                   (sockaddr*)&receiver, sizeof(receiver));

            char buffer[100];
            sockaddr_in from{};
            int fromLength = sizeof(from);

            int bytes = recvfrom(sock, buffer, sizeof(buffer) - 1, 0,
                                 (sockaddr*)&from, &fromLength);

            if (bytes > 0) {
                buffer[bytes] = '\0';
                string ack(buffer);

                string expectedACK =
                    "ACK|" + to_string(1 - sequence);

                if (ack == expectedACK) {
                    cout << "ACK " << (1 - sequence)
                         << " received successfully!\n";

                    acknowledged = true;
                    break;
                }
            }
            else {
                cout << "ACK not received! Timeout occurred.\n";
                cout << "Retransmitting Frame "
                     << sequence << "...\n";
            }
        }

        if (!acknowledged) {
            cout << "Maximum retries reached. Transmission failed.\n";
            closesocket(sock);
            WSACleanup();
            return 1;
        }

        // Alternate sequence number
        sequence = 1 - sequence;
    }

    cout << "\nAll frames transmitted successfully!\n";

    string endMessage = "END";

    sendto(sock, endMessage.c_str(), (int)endMessage.length(), 0,
           (sockaddr*)&receiver, sizeof(receiver));

    closesocket(sock);
    WSACleanup();

    return 0;
}
