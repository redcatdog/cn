
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET client = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in receiver{};
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(8080);
    receiver.sin_addr.s_addr = inet_addr("127.0.0.1");

    DWORD timeout = 2000;
    setsockopt(client, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    string frames[] = {
        "Hello", "Computer Networks", "Go Back N",
        "Sliding Window", "Acknowledgement", "Thank You"
    };

    int total = 6;
    int windowSize = 4;
    int base = 0;
    int nextSeq = 0;
    char buffer[1024];

    while (base < total) {

        // Send frames within the window
        while (nextSeq < base + windowSize &&
               nextSeq < total) {

            string msg = to_string(nextSeq) + "|" +
                         frames[nextSeq];

            cout << "Sending Frame " << nextSeq << endl;

            sendto(client, msg.c_str(), msg.size(), 0,
                   (sockaddr*)&receiver, sizeof(receiver));

            nextSeq++;
        }

        // Wait for acknowledgement
        sockaddr_in from{};
        int len = sizeof(from);

        int n = recvfrom(client, buffer, sizeof(buffer) - 1, 0,
                         (sockaddr*)&from, &len);

        if (n > 0) {
            buffer[n] = '\0';
            string ack(buffer);

            cout << "Received " << ack << endl;

            int ackNo = stoi(ack.substr(4));

            if (ackNo > base && ackNo <= nextSeq) {
                base = ackNo;
            }
            else {
                cout << "Duplicate ACK received." << endl;
            }
        }
        else {
            cout << "Timeout! Go-Back-N retransmission."
                 << endl;

            // Retransmit all unacknowledged frames
            for (int i = base; i < nextSeq; i++) {
                string msg = to_string(i) + "|" + frames[i];

                cout << "Retransmitting Frame " << i << endl;

                sendto(client, msg.c_str(), msg.size(), 0,
                       (sockaddr*)&receiver, sizeof(receiver));
            }
        }
    }

    string end = "END";
    sendto(client, end.c_str(), end.size(), 0,
           (sockaddr*)&receiver, sizeof(receiver));

    cout << "All frames transmitted successfully." << endl;

    closesocket(client);
    WSACleanup();
    return 0;
}
