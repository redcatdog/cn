
#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

// Hamming Error Detection and Correction
string hammingDecode(string received) {
    int bits[12] = {0};

    for (int i = 1; i <= 11; i++)
        bits[i] = received[i - 1] - '0';

    // Calculate syndrome
    int p1 = bits[1] ^ bits[3] ^ bits[5]
           ^ bits[7] ^ bits[9] ^ bits[11];

    int p2 = bits[2] ^ bits[3] ^ bits[6]
           ^ bits[7] ^ bits[10] ^ bits[11];

    int p4 = bits[4] ^ bits[5] ^ bits[6] ^ bits[7];

    int p8 = bits[8] ^ bits[9] ^ bits[10] ^ bits[11];

    int errorPosition = p1 + 2*p2 + 4*p4 + 8*p8;

    if (errorPosition != 0 && errorPosition <= 11) {
        cout << "Error detected at bit position: "
             << errorPosition << endl;

        bits[errorPosition] ^= 1;

        cout << "Error corrected successfully!\n";
    }
    else {
        cout << "No error detected.\n";
    }

    // Extract original data bits
    string data = "";

    data += char(bits[3] + '0');
    data += char(bits[5] + '0');
    data += char(bits[6] + '0');
    data += char(bits[7] + '0');
    data += char(bits[9] + '0');
    data += char(bits[10] + '0');
    data += char(bits[11] + '0');

    return data;
}

// Binary to character
char binaryToChar(string binary) {
    int value = 0;

    for (char bit : binary)
        value = value * 2 + (bit - '0');

    return char(value);
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET serverSocket =
        socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    sockaddr_in serverAddress{};

    serverAddress.sin_family = AF_INET;
    serverAddress.sin_addr.s_addr = INADDR_ANY;
    serverAddress.sin_port = htons(8080);

    if (bind(serverSocket, (sockaddr*)&serverAddress,
             sizeof(serverAddress)) == SOCKET_ERROR) {
        cout << "Bind failed: " << WSAGetLastError() << endl;
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    listen(serverSocket, 1);

    cout << "Receiver waiting on port 8080...\n";

    SOCKET clientSocket = accept(serverSocket, nullptr, nullptr);

    if (clientSocket == INVALID_SOCKET) {
        cout << "Connection failed!\n";
        closesocket(serverSocket);
        WSACleanup();
        return 1;
    }

    cout << "Sender connected!\n";

    string receivedData;
    char buffer[1024];
    int bytesReceived;

    while ((bytesReceived = recv(clientSocket, buffer,
                                 sizeof(buffer), 0)) > 0) {
        receivedData.append(buffer, bytesReceived);
    }

    if (!receivedData.empty() && receivedData.back() == '\n')
        receivedData.pop_back();

    cout << "\nReceived Hamming data:\n";
    cout << receivedData << endl;

    string originalMessage = "";

    for (size_t i = 0; i + 11 <= receivedData.length(); i += 11) {
        string block = receivedData.substr(i, 11);

        cout << "\nHamming block: " << block << endl;

        string ascii = hammingDecode(block);

        char ch = binaryToChar(ascii);

        cout << "Corrected ASCII: " << ascii << endl;
        cout << "Character: " << ch << endl;

        originalMessage += ch;
    }

    cout << "\nFinal original message:\n";
    cout << originalMessage << endl;

    closesocket(clientSocket);
    closesocket(serverSocket);
    WSACleanup();

    return 0;
}
