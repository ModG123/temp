#include <iostream>
#include <string>
#include <vector>
#include <sstream>
#include <iomanip>
using namespace std;

int hexValue(char c) {
    if (c >= '0' && c <= '9') return c - '0';
    if (c >= 'a' && c <= 'f') return c - 'a' + 10;
    if (c >= 'A' && c <= 'F') return c - 'A' + 10;
    return -1;
}

string macAddress(const vector<unsigned char> &b, int start) {
    ostringstream out;
    for (int i = 0; i < 6; i++) {
        if (i) out << ":";
        out << hex << setw(2) << setfill('0') << (int)b[start + i];
    }
    return out.str();
}

string ipAddress(const vector<unsigned char> &b, int start) {
    ostringstream out;
    out << dec << (int)b[start] << "." << (int)b[start + 1] << "."
        << (int)b[start + 2] << "." << (int)b[start + 3];
    return out.str();
}

int main() {
    cout << "Paste packet bytes copied from Wireshark (Hex Stream):\n";
    cout << "Example: 00112233445566778899aabb080045000028...\n> ";
    string input;
    getline(cin, input);

    string hexDigits;
    for (char c : input) {
        if (hexValue(c) >= 0) hexDigits += c;
        else if (c == 'x' || c == 'X') continue;
    }
    if (hexDigits.size() % 2 != 0) {
        cout << "Invalid hex input: odd number of hex digits." << endl;
        return 0;
    }
    vector<unsigned char> bytes;
    for (size_t i = 0; i < hexDigits.size(); i += 2)
        bytes.push_back((hexValue(hexDigits[i]) << 4) | hexValue(hexDigits[i + 1]));

    if (bytes.size() < 14) {
        cout << "Packet is too short for an Ethernet II header." << endl;
        return 0;
    }
    cout << "\nETHERNET II HEADER\n";
    cout << "Destination MAC: " << macAddress(bytes, 0) << endl;
    cout << "Source MAC:      " << macAddress(bytes, 6) << endl;
    unsigned int type = (bytes[12] << 8) | bytes[13];
    cout << "Type: 0x" << hex << type << dec;
    if (type == 0x0800) cout << " (IPv4)";
    else if (type == 0x0806) cout << " (ARP)";
    else if (type == 0x86DD) cout << " (IPv6)";
    cout << endl;

    if (type != 0x0800) {
        cout << "This simple program continues only for IPv4 packets." << endl;
        return 0;
    }
    if (bytes.size() < 34) { cout << "Packet is too short for IPv4." << endl; return 0; }

    int ip = 14;
    int version = bytes[ip] >> 4;
    int ipHeaderLength = (bytes[ip] & 0x0F) * 4;
    if (version != 4 || ipHeaderLength < 20 || bytes.size() < (size_t)(ip + ipHeaderLength)) {
        cout << "Invalid or incomplete IPv4 header." << endl;
        return 0;
    }
    unsigned int totalLength = (bytes[ip + 2] << 8) | bytes[ip + 3];
    unsigned int ttl = bytes[ip + 8];
    unsigned int protocol = bytes[ip + 9];
    cout << "\nIPV4 HEADER\n";
    cout << "Version: " << version << endl;
    cout << "Header length: " << ipHeaderLength << " bytes" << endl;
    cout << "Total length: " << totalLength << " bytes" << endl;
    cout << "TTL: " << ttl << endl;
    cout << "Protocol number: " << protocol;
    if (protocol == 6) cout << " (TCP)";
    else if (protocol == 17) cout << " (UDP)";
    else if (protocol == 1) cout << " (ICMP)";
    cout << endl;
    cout << "Source IP: " << ipAddress(bytes, ip + 12) << endl;
    cout << "Destination IP: " << ipAddress(bytes, ip + 16) << endl;

    int transport = ip + ipHeaderLength;
    if (protocol == 6) {
        if (bytes.size() < (size_t)(transport + 20)) { cout << "TCP header is incomplete." << endl; return 0; }
        unsigned int sourcePort = (bytes[transport] << 8) | bytes[transport + 1];
        unsigned int destPort = (bytes[transport + 2] << 8) | bytes[transport + 3];
        unsigned int dataOffset = (bytes[transport + 12] >> 4) * 4;
        unsigned int flags = bytes[transport + 13];
        unsigned int window = (bytes[transport + 14] << 8) | bytes[transport + 15];
        cout << "\nTCP HEADER\nSource port: " << sourcePort << "\nDestination port: " << destPort << endl;
        cout << "Sequence number: " << ((unsigned int)bytes[transport+4] << 24 | (unsigned int)bytes[transport+5] << 16 | (unsigned int)bytes[transport+6] << 8 | bytes[transport+7]) << endl;
        cout << "Acknowledgement number: " << ((unsigned int)bytes[transport+8] << 24 | (unsigned int)bytes[transport+9] << 16 | (unsigned int)bytes[transport+10] << 8 | bytes[transport+11]) << endl;
        cout << "Header length: " << dataOffset << " bytes\nWindow size: " << window << endl;
        cout << "Flags: " << ((flags & 0x02) ? "SYN " : "") << ((flags & 0x10) ? "ACK " : "")
             << ((flags & 0x01) ? "FIN " : "") << ((flags & 0x04) ? "RST " : "")
             << ((flags & 0x08) ? "PSH " : "") << ((flags & 0x20) ? "URG " : "") << endl;
    } else if (protocol == 17) {
        if (bytes.size() < (size_t)(transport + 8)) { cout << "UDP header is incomplete." << endl; return 0; }
        unsigned int sourcePort = (bytes[transport] << 8) | bytes[transport + 1];
        unsigned int destPort = (bytes[transport + 2] << 8) | bytes[transport + 3];
        unsigned int length = (bytes[transport + 4] << 8) | bytes[transport + 5];
        unsigned int checksum = (bytes[transport + 6] << 8) | bytes[transport + 7];
        cout << "\nUDP HEADER\nSource port: " << sourcePort << "\nDestination port: " << destPort
             << "\nUDP length: " << length << "\nChecksum: 0x" << hex << checksum << dec << endl;
    } else {
        cout << "No TCP or UDP header to display for this protocol." << endl;
    }
    return 0;
}
