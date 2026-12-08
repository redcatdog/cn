
#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>

#pragma comment(lib, "ws2_32.lib")

using namespace std;

// Convert character into 7-bit ASCII
string toBinary(unsigned char ch) {
    string binary = "";

    for (int i = 6; i >= 0; i--) {
        binary += ((ch >> i) & 1) ? '1' : '0';
    }

    return binary;
}

// Hamming (11,7) Encoding
string hammingEncode(string data) {
    int code[12] = {0};

    code[3] = data[0] - '0';
    code[5] = data[1] - '0';
    code[6] = data[2] - '0';
    code[7] = data[3] - '0';
    code[9] = data[4] - '0';
    code[10] = data[5] - '0';
    code[11] = data[6] - '0';

    // Even parity bits
    code[1] = code[3] ^ code[5] ^ code[7]
            ^ code[9] ^ code[11];

    code[2] = code[3] ^ code[6] ^ code[7]
            ^ code[10] ^ code[11];

    code[4] = code[5] ^ code[6] ^ code[7];

    code[8] = code[9] ^ code[10] ^ code[11];

    string result = "";

    for (int i = 1; i <= 11; i++)
        result += char(code[i] + '0');

    return result;
}

int main() {
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    SOCKET sock = socket(AF_INET, SOCK_STREAM, IPPROTO_TCP);

    sockaddr_in serverAddress{};
    serverAddress.sin_family = AF_INET;
    serverAddress.sin_port = htons(8080);

    serverAddress.sin_addr.s_addr = htonl(INADDR_LOOPBACK);

    cout << "Connecting to receiver...\n";

    if (connect(sock, (sockaddr*)&serverAddress,
                sizeof(serverAddress)) == SOCKET_ERROR) {
        cout << "Connection failed! Start receiver first.\n";
        closesocket(sock);
        WSACleanup();
        return 1;
    }

    cout << "Connected to receiver!\n";

    string message;
    cout << "Enter message: ";
    getline(cin, message);

    string encodedMessage = "";

    for (unsigned char ch : message) {
        string ascii = toBinary(ch);
        string hamming = hammingEncode(ascii);

        cout << ch << " -> ASCII: " << ascii
             << " -> Hamming: " << hamming << endl;

        encodedMessage += hamming;
    }

    cout << "\nEncoded data:\n" << encodedMessage << endl;

    // Introduce one bit error
    if (!encodedMessage.empty()) {
        encodedMessage[0] =
            (encodedMessage[0] == '0') ? '1' : '0';
    }

    cout << "\nData with error:\n" << encodedMessage << endl;

    encodedMessage += '\n';

    send(sock, encodedMessage.c_str(),
         (int)encodedMessage.length(), 0);

    cout << "\nMessage sent successfully!\n";

    shutdown(sock, SD_SEND);
    closesocket(sock);
    WSACleanup();

    return 0;
}
