#include <iostream>
#include <fstream>
#include <winsock2.h>
using namespace std;

int main() {
    WSADATA wsa;
    SOCKET server, client;
    sockaddr_in addr = {};
    char buffer[1024] = {0};

    WSAStartup(MAKEWORD(2,2), &wsa);

    server = socket(AF_INET, SOCK_STREAM, 0);

    addr.sin_family = AF_INET;
    addr.sin_port = htons(8080);
    addr.sin_addr.s_addr = INADDR_ANY;

    bind(server, (sockaddr*)&addr, sizeof(addr));

    listen(server, 1);

    client = accept(server, NULL, NULL);

    // Audio and Video Transfer Logic

    char choice;

    recv(client, &choice, 1, 0);

    ofstream file;

    if (choice == '1')
        file.open("received_audio.mp3", ios::binary);
    else
        file.open("received_video.mp4", ios::binary);

    int bytes;

    while ((bytes = recv(client, buffer, 1024, 0)) > 0) {

        file.write(buffer, bytes);
    }

    file.close();

    cout << "File received successfully!" << endl;

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}