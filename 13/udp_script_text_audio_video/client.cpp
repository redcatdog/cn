#include <iostream>
#include <winsock2.h>
#include <fstream>
#include <string>
#include <cstring>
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

    SOCKET client = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(PORT);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    int timeout = 2000;

    setsockopt(client, SOL_SOCKET, SO_RCVTIMEO,
               (char*)&timeout, sizeof(timeout));

    string files[4];

    cout << "Enter 4 file names:\n";

    for (int i = 0; i < 4; i++)
        cin >> files[i];

    for (int f = 0; f < 4; f++)
    {
        ifstream file(files[f], ios::binary);

        if (!file)
        {
            cout << "Cannot open file: " << files[f] << endl;
            continue;
        }

        FileInfo info{};
        string name = files[f].substr(files[f].find_last_of("\\/") == string::npos
                                      ? 0 : files[f].find_last_of("\\/") + 1);

       strncpy(info.filename, name.c_str(),
        sizeof(info.filename) - 1);

        file.seekg(0, ios::end);
        info.filesize = file.tellg();
        file.seekg(0, ios::beg);
        

        int ack = 0;

        sendto(client, (char*)&info, sizeof(info), 0,
               (sockaddr*)&server, sizeof(server));

        recvfrom(client, (char*)&ack, sizeof(ack), 0, NULL, NULL);

        cout << "Sending: " << info.filename << endl;

        int seq = 0;

        while (file)
        {
            Packet p{};
            p.seq = seq;

            file.read(p.data, SIZE);
            p.len = file.gcount();

            if (p.len <= 0)
                break;

            bool delivered = false;

            while (!delivered)
            {
                sendto(client, (char*)&p, sizeof(p), 0,
                       (sockaddr*)&server, sizeof(server));

                ack = -1;

                int n = recvfrom(client, (char*)&ack, sizeof(ack),
                                 0, NULL, NULL);

                if (n == sizeof(ack) && ack == seq)
                    delivered = true;
            }

            seq++;
        }

        file.close();

        cout << "File sent successfully: "
             << info.filename << endl;
    }

    closesocket(client);
    WSACleanup();

    return 0;
}
