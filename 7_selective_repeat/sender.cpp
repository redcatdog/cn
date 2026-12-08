#include <iostream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    SOCKET client;
    sockaddr_in addr = {};
    char buffer[1024] = {0};

    WSAStartup(MAKEWORD(2,2), &wsa);

    client = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = inet_addr("127.0.0.1");

    connect(client, (sockaddr*)&addr, sizeof(addr));

    // Selective Repeat Logic

    int totalFrames = 6;
    int windowSize = 3;
    int base = 0;

    bool acked[6] = {false};

    while (base < totalFrames) {

        int end = base + windowSize;

        if (end > totalFrames)
            end = totalFrames;

        // Send only unacknowledged frames
        for (int i = base; i < end; i++) {

            if (!acked[i]) {

                char frame = '0' + i;

                cout << "Sending Frame " << i << endl;

                send(client, &frame, 1, 0);
            }
        }

        // Receive acknowledgements
        while (base < end) {

            fd_set readSet;
            FD_ZERO(&readSet);
            FD_SET(client, &readSet);

            timeval timeout = {3, 0};

            if (select(0, &readSet, NULL, NULL, &timeout) == 0) {
                cout << "Timeout! Retransmitting missing frames"
                     << endl;
                break;
            }

            int bytes = recv(client, buffer, 1, 0);

            if (bytes <= 0) {
                closesocket(client);
                WSACleanup();
                return 0;
            }

            int ack = buffer[0] - '0';

            cout << "Received ACK " << ack << endl;

            acked[ack] = true;

            while (base < totalFrames && acked[base])
                base++;
        }
    }

    cout << "All frames transmitted successfully!" << endl;

    closesocket(client);
    WSACleanup();

    return 0;
}