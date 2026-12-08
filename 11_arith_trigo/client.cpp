#include <iostream>
#include <cstdio>
#include <cstring>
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

    // Calculator Logic

    int choice;
    double a, b = 0;
    char op[10];

    cout << "1. Arithmetic" << endl;
    cout << "2. Trigonometry" << endl;
    cout << "Enter choice: ";
    cin >> choice;

    if (choice == 1) {

        cout << "Enter expression (e.g. 10 + 5): ";
        cin >> a >> op >> b;
    }
    else {

        cout << "Enter operation (sin/cos/tan): ";
        cin >> op;

        cout << "Enter angle in degrees: ";
        cin >> a;
    }

    sprintf(buffer, "%s %lf %lf", op, a, b);

    send(client, buffer, strlen(buffer), 0);

    int bytes = recv(client, buffer, 1023, 0);

    buffer[bytes] = '\0';

    cout << "Result: " << buffer << endl;

    closesocket(client);
    WSACleanup();

    return 0;
}