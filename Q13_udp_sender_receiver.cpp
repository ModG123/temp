// Question 13: UDP File Transfer
// Select Receiver on one terminal and Sender on the other terminal.

#include <iostream>
#include <fstream>
#include <string>
#include <cstdint>
#include <cstring>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <unistd.h>
using namespace std;

struct Packet {
    uint32_t sequence;
    uint32_t size;
    char data[1024];
};

void runReceiver() {
    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) { perror("socket"); return; }

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(5003);
    address.sin_addr.s_addr = INADDR_ANY;

    if (bind(sock, (sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind"); close(sock); return;
    }

    ofstream out("received_udp_file.bin", ios::binary);
    if (!out) {
        cout << "Cannot create output file." << endl;
        close(sock);
        return;
    }

    uint32_t expected = 0;
    cout << "UDP receiver waiting on port 5003..." << endl;

    while (true) {
        Packet packet{};
        sockaddr_in sender{};
        socklen_t senderLength = sizeof(sender);
        int n = recvfrom(sock, &packet, sizeof(packet), 0,
                         (sockaddr*)&sender, &senderLength);
        if (n < (int)(2 * sizeof(uint32_t))) continue;

        uint32_t sequence = ntohl(packet.sequence);
        uint32_t size = ntohl(packet.size);
        if (size > sizeof(packet.data) || n < (int)(2 * sizeof(uint32_t) + size))
            continue;

        bool finished = false;
        if (sequence == expected) {
            if (size > 0) out.write(packet.data, size);
            expected++;
            if (size == 0) finished = true;
        }

        uint32_t ack = htonl(sequence);
        sendto(sock, &ack, sizeof(ack), 0, (sockaddr*)&sender, senderLength);

        if (finished) break;
    }

    out.close();
    close(sock);
    cout << "File received as received_udp_file.bin" << endl;
}

void runSender() {
    string ip, fileName;
    cout << "Enter receiver IP (127.0.0.1 for same computer): ";
    cin >> ip;
    cout << "Enter file name/path: ";
    cin >> fileName;

    ifstream in(fileName, ios::binary);
    if (!in) {
        cout << "Cannot open file." << endl;
        return;
    }

    int sock = socket(AF_INET, SOCK_DGRAM, 0);
    if (sock < 0) { perror("socket"); return; }

    sockaddr_in receiver{};
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(5003);
    if (inet_pton(AF_INET, ip.c_str(), &receiver.sin_addr) != 1) {
        cout << "Invalid IP address." << endl;
        close(sock);
        return;
    }

    timeval timeout{};
    timeout.tv_sec = 2;
    setsockopt(sock, SOL_SOCKET, SO_RCVTIMEO, &timeout, sizeof(timeout));

    uint32_t sequence = 0;
    while (true) {
        Packet packet{};
        in.read(packet.data, sizeof(packet.data));
        int count = (int)in.gcount();
        packet.sequence = htonl(sequence);
        packet.size = htonl(count);

        bool acknowledged = false;
        for (int attempt = 1; attempt <= 5 && !acknowledged; attempt++) {
            sendto(sock, &packet, sizeof(packet), 0,
                   (sockaddr*)&receiver, sizeof(receiver));

            uint32_t ack = 0;
            sockaddr_in from{};
            socklen_t fromLength = sizeof(from);
            int n = recvfrom(sock, &ack, sizeof(ack), 0,
                             (sockaddr*)&from, &fromLength);
            if (n == (int)sizeof(ack) && ntohl(ack) == sequence)
                acknowledged = true;
            else
                cout << "ACK not received. Sending packet again..." << endl;
        }

        if (!acknowledged) {
            cout << "Transfer stopped because ACK was not received." << endl;
            close(sock);
            return;
        }

        if (count == 0) break;
        sequence++;
    }

    in.close();
    close(sock);
    cout << "UDP file sent successfully." << endl;
}

int main() {
    int role;
    cout << "QUESTION 13 - UDP FILE TRANSFER\n";
    cout << "1. Receiver\n2. Sender\nEnter role: ";
    cin >> role;

    if (role == 1) runReceiver();
    else if (role == 2) runSender();
    else cout << "Invalid choice." << endl;
    return 0;
}
