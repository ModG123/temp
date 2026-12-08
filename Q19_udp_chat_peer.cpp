#include <iostream>
#include <thread>
#include <atomic>
#include <string>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int main() {
    string peerIP; int localPort, peerPort;
    cout << "Enter this computer's listen port: "; cin >> localPort;
    cout << "Enter peer IP address: "; cin >> peerIP;
    cout << "Enter peer listen port: "; cin >> peerPort;
    cin.ignore();

    int s = socket(AF_INET, SOCK_DGRAM, 0);
    if (s < 0) { perror("socket"); return 1; }
    sockaddr_in local{}; local.sin_family = AF_INET;
    local.sin_port = htons(localPort); local.sin_addr.s_addr = INADDR_ANY;
    if (bind(s, (sockaddr*)&local, sizeof(local)) < 0) { perror("bind"); return 1; }

    sockaddr_in peer{}; peer.sin_family = AF_INET; peer.sin_port = htons(peerPort);
    if (inet_pton(AF_INET, peerIP.c_str(), &peer.sin_addr) != 1) { cout << "Invalid peer IP." << endl; return 1; }

    atomic<bool> running(true);
    thread receiver([&]() {
        char buffer[1024];
        while (running) {
            sockaddr_in from{}; socklen_t length = sizeof(from);
            int n = recvfrom(s, buffer, sizeof(buffer), 0, (sockaddr*)&from, &length);
            if (n > 0) { cout << "\nPeer: "; cout.write(buffer, n); cout << endl; }
            else if (!running) break;
        }
    });

    cout << "UDP chat started. Enter /exit to close.\n";
    string message;
    while (getline(cin, message)) {
        if (message == "/exit") break;
        if (!message.empty()) sendto(s, message.c_str(), message.size(), 0, (sockaddr*)&peer, sizeof(peer));
    }
    running = false;
    shutdown(s, SHUT_RDWR); close(s); receiver.join();
    return 0;
}
