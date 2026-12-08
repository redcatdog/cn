
#include <iostream>
#include <vector>
#include <sstream>
#include <iomanip>
#include <string>
#include <cctype>
using namespace std;

// Read 2 bytes
int get16(vector<int>& b, int i) {
    return (b[i] << 8) | b[i + 1];
}

// Display MAC address
void mac(vector<int>& b, int start) {
    for (int i = start; i < start + 6; i++) {
        if (i > start) cout << ":";
        cout << hex << setw(2) << setfill('0') << b[i];
    }
    cout << dec;
}

// Display IP address
void ip(vector<int>& b, int start) {
    for (int i = start; i < start + 4; i++) {
        if (i > start) cout << ".";
        cout << b[i];
    }
}

int main() {
    vector<int> b;
    string line, hexData;

    cout << "Enter packet bytes in hexadecimal:\n";
    getline(cin, line);

    // Remove spaces
    for (char c : line) {
        if (!isspace((unsigned char)c))
            hexData += c;
    }

    // Convert hexadecimal into bytes
    if (hexData.size() % 2 != 0) {
        cout << "Invalid hexadecimal data";
        return 0;
    }

    for (int i = 0; i < (int)hexData.size(); i += 2) {
        try {
            int value = stoi(hexData.substr(i, 2), nullptr, 16);
            b.push_back(value);
        }
        catch (...) {
            cout << "Invalid hexadecimal data";
            return 0;
        }
    }

    // Ethernet Header
    if (b.size() < 14) {
        cout << "Invalid Ethernet packet";
        return 0;
    }

    cout << "\n--- ETHERNET HEADER ---\n";

    cout << "Destination MAC: ";
    mac(b, 0);

    cout << "\nSource MAC: ";
    mac(b, 6);

    int type = get16(b, 12);

    cout << "\nEtherType: 0x"
         << hex << type << dec;

    if (type != 0x0800) {
        cout << "\nOnly IPv4 packets are supported";
        return 0;
    }

    // IP Header
    if (b.size() < 34) {
        cout << "\nIncomplete IP header";
        return 0;
    }

    int ihl = (b[14] & 15) * 4;

    if (ihl < 20 || b.size() < 14 + ihl) {
        cout << "\nInvalid IP header";
        return 0;
    }

    cout << "\n\n--- IP HEADER ---\n";

    cout << "Version: " << (b[14] >> 4);
    cout << "\nHeader Length: " << ihl << " bytes";
    cout << "\nTotal Length: " << get16(b, 16);
    cout << "\nTTL: " << b[22];
    cout << "\nProtocol: " << b[23];

    cout << "\nSource IP: ";
    ip(b, 26);

    cout << "\nDestination IP: ";
    ip(b, 30);

    int protocol = b[23];
    int pos = 14 + ihl;

    // TCP Header
    if (protocol == 6) {

        if (b.size() < pos + 20) {
            cout << "\nIncomplete TCP header";
            return 0;
        }

        cout << "\n\n--- TCP HEADER ---\n";

        cout << "Source Port: " << get16(b, pos);
        cout << "\nDestination Port: " << get16(b, pos + 2);

        unsigned int seq =
            ((unsigned int)b[pos+4] << 24) |
            ((unsigned int)b[pos+5] << 16) |
            ((unsigned int)b[pos+6] << 8) |
            b[pos+7];

        cout << "\nSequence Number: " << seq;

        int hlen = (b[pos + 12] >> 4) * 4;

        cout << "\nTCP Header Length: "
             << hlen << " bytes";
    }

    // UDP Header
    else if (protocol == 17) {

        if (b.size() < pos + 8) {
            cout << "\nIncomplete UDP header";
            return 0;
        }

        cout << "\n\n--- UDP HEADER ---\n";

        cout << "Source Port: " << get16(b, pos);
        cout << "\nDestination Port: " << get16(b, pos + 2);
        cout << "\nUDP Length: " << get16(b, pos + 4);

        cout << "\nChecksum: 0x"
             << hex << get16(b, pos + 6) << dec;
    }

    else {
        cout << "\nOther IP Protocol";
    }

    cout << "\n\nPacket Analysis Completed!\n";

    return 0;
}
