#include <iostream>
#include <fstream>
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

    // Audio and Video Transfer Logic

    char choice;

    cout << "1. Audio File Transfer" << endl;
    cout << "2. Video File Transfer" << endl;
    cout << "Enter choice: ";
    cin >> choice;

    send(client, &choice, 1, 0);

    ifstream file;

    if (choice == '1')
        file.open("audio.mp3", ios::binary);
    else
        file.open("video.mp4", ios::binary);

    int bytes;

    while (file.read(buffer, 1024) || file.gcount() > 0) {

        bytes = file.gcount();

        int sent = 0;

        while (sent < bytes) {
            sent += send(client, buffer + sent,
                         bytes - sent, 0);
        }
    }

    file.close();

    cout << "File sent successfully!" << endl;

    closesocket(client);
    WSACleanup();

    return 0;
}