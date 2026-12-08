// Question 10: TCP Hello and TCP File Transfer
// The same program can run as sender or receiver.

#include <iostream>
#include <fstream>
#include <string>
#include <cstring>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

bool sendAll(int sock, const char *data, int size) {
    int sent = 0;
    while (sent < size) {
        int n = send(sock, data + sent, size - sent, 0);
        if (n <= 0) return false;
        sent += n;
    }
    return true;
}

int startReceiver(int port) {
    int server = socket(AF_INET, SOCK_STREAM, 0);
    if (server < 0) { perror("socket"); return -1; }

    int option = 1;
    setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option));

    sockaddr_in address{};
    address.sin_family = AF_INET;
    address.sin_port = htons(port);
    address.sin_addr.s_addr = INADDR_ANY;

    if (bind(server, (sockaddr*)&address, sizeof(address)) < 0) {
        perror("bind"); close(server); return -1;
    }
    if (listen(server, 5) < 0) {
        perror("listen"); close(server); return -1;
    }

    cout << "Waiting for sender on port " << port << "..." << endl;
    int client = accept(server, nullptr, nullptr);
    if (client < 0) perror("accept");
    close(server);
    return client;
}

int connectToReceiver(const string &ip, int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) { perror("socket"); return -1; }

    sockaddr_in receiver{};
    receiver.sin_family = AF_INET;
    receiver.sin_port = htons(port);
    if (inet_pton(AF_INET, ip.c_str(), &receiver.sin_addr) != 1) {
        cout << "Invalid IP address." << endl;
        close(sock);
        return -1;
    }
    if (connect(sock, (sockaddr*)&receiver, sizeof(receiver)) < 0) {
        perror("connect"); close(sock); return -1;
    }
    return sock;
}

void helloReceiver() {
    int client = startReceiver(5000);
    if (client < 0) return;

    string message;
    char buffer[1024];
    int n;
    while ((n = recv(client, buffer, sizeof(buffer), 0)) > 0)
        message.append(buffer, n);

    cout << "Sender says: " << message << endl;
    string reply = "Hello from receiver";
    sendAll(client, reply.c_str(), (int)reply.size());
    close(client);
}

void helloSender() {
    string ip, message;
    cout << "Enter receiver IP (127.0.0.1 for same computer): ";
    cin >> ip;
    cin.ignore();
    cout << "Enter your hello message: ";
    getline(cin, message);

    int sock = connectToReceiver(ip, 5000);
    if (sock < 0) return;
    if (!sendAll(sock, message.c_str(), (int)message.size())) {
        perror("send"); close(sock); return;
    }
    shutdown(sock, SHUT_WR);

    char reply[1024] = {0};
    int n = recv(sock, reply, sizeof(reply) - 1, 0);
    if (n > 0) cout << "Receiver reply: " << string(reply, n) << endl;
    close(sock);
}

void fileReceiver() {
    int client = startReceiver(5001);
    if (client < 0) return;

    ofstream out("received_tcp_file.bin", ios::binary);
    if (!out) {
        cout << "Cannot create output file." << endl;
        close(client);
        return;
    }

    char buffer[4096];
    int n;
    while ((n = recv(client, buffer, sizeof(buffer), 0)) > 0)
        out.write(buffer, n);

    out.close();
    cout << "File received as received_tcp_file.bin" << endl;
    close(client);
}

void fileSender() {
    string ip, fileName;
    cout << "Enter receiver IP: ";
    cin >> ip;
    cout << "Enter file name/path: ";
    cin >> fileName;

    ifstream in(fileName, ios::binary);
    if (!in) {
        cout << "Cannot open file." << endl;
        return;
    }

    int sock = connectToReceiver(ip, 5001);
    if (sock < 0) return;

    char buffer[4096];
    bool ok = true;
    while (in) {
        in.read(buffer, sizeof(buffer));
        int count = (int)in.gcount();
        if (count > 0 && !sendAll(sock, buffer, count)) {
            perror("send");
            ok = false;
            break;
        }
    }

    shutdown(sock, SHUT_WR);
    close(sock);
    in.close();
    if (ok) cout << "TCP file sent successfully." << endl;
}

int main() {
    int task, role;
    cout << "QUESTION 10 - TCP PROGRAM\n";
    cout << "1. Say Hello\n2. File Transfer\nEnter choice: ";
    cin >> task;
    cout << "1. Receiver (Server)\n2. Sender (Client)\nEnter role: ";
    cin >> role;

    if (task == 1 && role == 1) helloReceiver();
    else if (task == 1 && role == 2) helloSender();
    else if (task == 2 && role == 1) fileReceiver();
    else if (task == 2 && role == 2) fileSender();
    else cout << "Invalid choice." << endl;
    return 0;
}
