#include <iostream>
#include <winsock2.h>
#include <fstream>
#include <string>
using namespace std;

#pragma comment(lib, "ws2_32.lib")

#define PORT 5000
#define SIZE 1024

struct FileInfo
{
    char filename[256];
    long long filesize;
};

struct Packet
{
    int seq;
    int len;
    char data[SIZE];
};

int main()
{
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET server = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in addr{}, client{};
    addr.sin_family = AF_INET;
    addr.sin_port = htons(PORT);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));

    cout << "UDP Server waiting for files..." << endl;

    int clen = sizeof(client);

    for (int f = 0; f < 4; f++)
    {
        FileInfo info;

        recvfrom(server, (char*)&info, sizeof(info), 0,
                 (sockaddr*)&client, &clen);

        string filename = "received_" + string(info.filename);

        ofstream file(filename, ios::binary);

        int ack = 1;

        sendto(server, (char*)&ack, sizeof(ack), 0,
               (sockaddr*)&client, clen);

        cout << "Receiving: " << info.filename << endl;

        long long received = 0;
        int expected = 0;

        while (received < info.filesize)
        {
            Packet p{};

            recvfrom(server, (char*)&p, sizeof(p), 0,
                     (sockaddr*)&client, &clen);

            if (p.seq == expected && p.len > 0)
            {
                file.write(p.data, p.len);
                received += p.len;
                expected++;
            }

            ack = expected - 1;

            if (p.seq < expected)
                ack = p.seq;

            sendto(server, (char*)&ack, sizeof(ack), 0,
                   (sockaddr*)&client, clen);
        }

        file.close();

        cout << "File received successfully: "
             << filename << endl;
    }

    closesocket(server);
    WSACleanup();

    return 0;
}