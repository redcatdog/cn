#include <iostream>
#include <string>
#include <winsock2.h>
#include <ws2tcpip.h>
using namespace std;

// Modulo-2 division
string divide(string data, string generator) {
    int n = data.length();
    int m = generator.length();

    for (int i = 0; i <= n - m; i++) {
        if (data[i] == '1') {
            for (int j = 0; j < m; j++) {
                data[i + j] =
                    (data[i + j] == generator[j]) ? '0' : '1';
            }
        }
    }

    return data.substr(n - m + 1);
}

// Send a complete message
void sendMessage(SOCKET sock, string msg) {
    msg += '\n';
    int total = 0;

    while (total < (int)msg.length()) {
        int n = send(sock, msg.c_str() + total,
                     msg.length() - total, 0);

        if (n <= 0)
            return;

        total += n;
    }
}

// Receive a complete message
string receiveMessage(SOCKET sock) {
    string msg;
    char ch;

    while (recv(sock, &ch, 1, 0) > 0) {
        if (ch == '\n')
            return msg;

        msg += ch;
    }

    return "";
}

int main() {
    string data;
    string generator = "1011";
    int errorPos;

    cout << "Enter binary data: ";
    cin >> data;

    if (data.find_first_not_of("01") != string::npos) {
        cout << "Invalid binary data!" << endl;
        return 1;
    }

    cout << "Generator polynomial: "
         << generator << endl;

    // Append zeros
    string appended = data +
        string(generator.length() - 1, '0');

    // Calculate CRC remainder
    string remainder = divide(appended, generator);

    // Generate codeword
    string codeword = data + remainder;

    cout << "Appended data: " << appended << endl;
    cout << "CRC remainder: " << remainder << endl;
    cout << "Original codeword: " << codeword << endl;

    string transmitted = codeword;

    cout << "Enter error position (0 for no error): ";
    cin >> errorPos;

    if (errorPos < 0 ||errorPos > (int)codeword.length()) {
        cout << "Invalid error position!" << endl;
        return 1;
    }

    // Introduce error
    if (errorPos > 0) {
        transmitted[errorPos - 1] = (transmitted[errorPos - 1] == '0') ? '1' : '0';
    }

    cout << "Transmitted codeword: "
         << transmitted << endl;

    // Initialize Winsock
    WSADATA wsa;
    WSAStartup(MAKEWORD(2, 2), &wsa);

    // Create socket
    SOCKET sock = socket(AF_INET, SOCK_STREAM, 0);

    // Configure server address
    sockaddr_in server = {};
    server.sin_family = AF_INET;
    server.sin_port = htons(9091);
    server.sin_addr.s_addr = inet_addr("127.0.0.1");

    // Connect to receiver
    connect(sock, (sockaddr*)&server, sizeof(server));

    // Send codeword
    sendMessage(sock, transmitted);

    // Receive response
    string response = receiveMessage(sock);

    cout << "Receiver response: "
         << response << endl;

    // Retransmit if error detected
    if (response == "NAK") {
        cout << "Error detected by receiver." << endl;

        cout << "Retransmitting correct codeword: "
             << codeword << endl;

        sendMessage(sock, codeword);

        response = receiveMessage(sock);

        cout << "Receiver response: "
             << response << endl;
    }

    if (response == "ACK")
        cout << "Data transmitted successfully!" << endl;
    else
        cout << "Transmission unsuccessful!" << endl;

    // Close socket
    closesocket(sock);
    WSACleanup();

    return 0;
}