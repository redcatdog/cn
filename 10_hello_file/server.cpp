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

    // Part A: Hello Exchange

    int received = 0;

    while (received < 17) {
        received += recv(client, buffer + received, 17 - received, 0);
    }

    buffer[17] = '\0';

    cout << buffer << endl;

    send(client, "Hello from Server", 17, 0);

    // Part B: File Transfer

    ofstream file("output.txt", ios::binary);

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