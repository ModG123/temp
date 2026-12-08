// Question 12: TCP Audio and Video File Transfer
// This one program can act as sender or receiver.

#include <iostream>
#include <fstream>
#include <string>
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
    cout << "Waiting for media file on port " << port << "..." << endl;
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
        cout << "Invalid IP address." << endl; close(sock); return -1;
    }
    if (connect(sock, (sockaddr*)&receiver, sizeof(receiver)) < 0) {
        perror("connect"); close(sock); return -1;
    }
    return sock;
}

void receiveMedia(int task) {
    int port = (task == 1) ? 5005 : 5006;
    string outputName = (task == 1) ? "received_audio.bin" : "received_video.bin";

    int client = startReceiver(port);
    if (client < 0) return;
    ofstream out(outputName, ios::binary);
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
    close(client);
    cout << "File received as " << outputName << endl;
}

void sendMedia(int task) {
    int port = (task == 1) ? 5005 : 5006;
    string ip, fileName;
    cout << "Enter receiver IP: ";
    cin >> ip;
    cout << "Enter media file path: ";
    cin >> fileName;

    ifstream in(fileName, ios::binary);
    if (!in) {
        cout << "Cannot open file. Check the file path." << endl;
        return;
    }

    int sock = connectToReceiver(ip, port);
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
    if (ok) cout << "Media file sent successfully." << endl;
}

int main() {
    int task, role;
    cout << "QUESTION 12 - TCP MEDIA TRANSFER\n";
    cout << "1. Audio File Transfer\n2. Video File Transfer\nEnter choice: ";
    cin >> task;
    cout << "1. Receiver\n2. Sender\nEnter role: ";
    cin >> role;

    if ((task != 1 && task != 2) || (role != 1 && role != 2)) {
        cout << "Invalid choice." << endl;
        return 1;
    }
    if (role == 1) receiveMedia(task);
    else sendMedia(task);
    return 0;
}
