
#include <iostream>
#include <winsock2.h>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr{}, client{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));

    int len = sizeof(client);
    int expected = 0;
    bool dropFrame1 = true;
    char buffer[1024];

    cout << "Receiver waiting..." << endl;

    while (true) {
        int n = recvfrom(server, buffer, sizeof(buffer) - 1, 0,
                         (sockaddr*)&client, &len);

        if (n <= 0) continue;

        buffer[n] = '\0';
        string msg(buffer);

        if (msg == "END") break;

        int pos = msg.find('|');
        int seq = stoi(msg.substr(0, pos));
        string data = msg.substr(pos + 1);

        cout << "Received Frame " << seq
             << ": " << data << endl;

        if (seq == 1 && dropFrame1) {
            cout << "Frame 1 intentionally lost!" << endl;
            dropFrame1 = false;
        }
        else if (seq == expected) {
            cout << "Frame accepted." << endl;
            expected++;
        }
        else {
            cout << "Out-of-order/duplicate frame discarded."
                 << endl;
        }

        string ack = "ACK|" + to_string(expected);

        sendto(server, ack.c_str(), ack.size(), 0,
               (sockaddr*)&client, len);

        cout << "Sent " << ack << endl;
    }

    closesocket(server);
    WSACleanup();
    return 0;
}
