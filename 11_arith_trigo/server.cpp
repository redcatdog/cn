#include <iostream>
#include <cstdio>
#include <cstring>
#include <cmath>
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

    // Calculator Logic

    double a, b, result = 0;
    char op[10];

    int bytes = recv(client, buffer, 1023, 0);

    buffer[bytes] = '\0';

    sscanf(buffer, "%s %lf %lf", op, &a, &b);

    cout << "Received: " << buffer << endl;

    // Arithmetic Operations

    if (strcmp(op, "+") == 0)
        result = a + b;

    else if (strcmp(op, "-") == 0)
        result = a - b;

    else if (strcmp(op, "*") == 0)
        result = a * b;

    else if (strcmp(op, "/") == 0)
        result = a / b;

    // Trigonometric Operations

    else {

        double rad = a * 3.141592653589793 / 180;

        if (strcmp(op, "sin") == 0)
            result = sin(rad);

        else if (strcmp(op, "cos") == 0)
            result = cos(rad);

        else if (strcmp(op, "tan") == 0)
            result = tan(rad);
    }

    sprintf(buffer, "%lf", result);

    send(client, buffer, strlen(buffer), 0);

    cout << "Result sent: " << result << endl;

    closesocket(client);
    closesocket(server);
    WSACleanup();

    return 0;
}