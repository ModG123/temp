// Question 18: TCP Multithreaded Chat
// Use the same program as server and client in two terminals.

#include <iostream>
#include <string>
#include <thread>
#include <atomic>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

bool sendAll(int sock, const string &message) {
    int sent = 0;
    while (sent < (int)message.size()) {
        int n = send(sock, message.c_str() + sent, message.size() - sent, 0);
        if (n <= 0) return false;
        sent += n;
    }
    return true;
}

void startChat(int sock, const string &otherSide) {
    atomic<bool> running(true);

    thread receiver([&]() {
        char buffer[1024];
        while (running) {
            int n = recv(sock, buffer, sizeof(buffer), 0);
            if (n <= 0) {
                running = false;
                break;
            }
            cout << "\n" << otherSide << ": ";
            cout.write(buffer, n);
            cout << flush;
        }
    });

    cout << "Chat connected. Type messages. Enter /exit to close.\n";
    string message;
    while (running && getline(cin, message)) {
        if (message == "/exit") break;
        if (!message.empty()) {
            if (!sendAll(sock, message + "\n")) {
                cout << "Message could not be sent." << endl;
                break;
            }
        }
    }

    running = false;
    shutdown(sock, SHUT_RDWR);
    receiver.join();
    close(sock);
}

void runServer() {
    int server = socket(AF_INET, SOCK_STREAM, 0);
    if (server < 0) { perror("socket"); return; }

    int option = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option));
    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(5007);
    address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server, (sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind"); close(server); return;
    }
    if (listen(server, 5) < 0) {
        perror("listen"); close(server); return;
    }

    cout << "TCP chat server waiting on port 5007..." << endl;
    int client = accept(server, nullptr, nullptr);
    if (client < 0) {
        perror("accept"); close(server); return;
    }
    close(server);
    startChat(client, "Client");
}

void runClient() {
    string ip;
    cout << "Enter chat server IP (127.0.0.1 for same computer): ";
    cin >> ip;
    cin.ignore();

    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) { perror("socket"); return; }

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(5007);
    if (inet_pton(AF_INET, ip.c_str(), &server.sin_addr) != 1) {
        cout << "Invalid IP address." << endl;
        close(sock);
        return;
    }
    if (connect(sock, (sockaddr*)&server, sizeof(server)) < 0) {
        perror("connect"); close(sock); return;
    }
    startChat(sock, "Server");
}

int main() {
    int role;
    cout << "QUESTION 18 - TCP MULTITHREADED CHAT\n";
    cout << "1. Server\n2. Client\nEnter role: ";
    cin >> role;

    if (role == 1) runServer();
    else if (role == 2) runClient();
    else cout << "Invalid choice." << endl;
    return 0;
}
