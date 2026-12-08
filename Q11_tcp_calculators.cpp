// Question 11: TCP Arithmetic and Trigonometry Calculator
// Run this same program on both computers/terminals.

#include <iostream>
#include <sstream>
#include <string>
#include <cmath>
#include <iomanip>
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

int startServer(int port) {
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
    cout << "Server waiting on port " << port << "..." << endl;
    int client = accept(server, nullptr, nullptr);
    if (client < 0) perror("accept");
    close(server);
    return client;
}

int connectToServer(const string &ip, int port) {
    int sock = socket(AF_INET, SOCK_STREAM, 0);
    if (sock < 0) { perror("socket"); return -1; }
    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(port);
    if (inet_pton(AF_INET, ip.c_str(), &server.sin_addr) != 1) {
        cout << "Invalid IP address." << endl; close(sock); return -1;
    }
    if (connect(sock, (sockaddr*)&server, sizeof(server)) < 0) {
        perror("connect"); close(sock); return -1;
    }
    return sock;
}

string receiveRequest(int sock) {
    string request;
    char buffer[256];
    int n;
    while ((n = recv(sock, buffer, sizeof(buffer), 0)) > 0)
        request.append(buffer, n);
    return request;
}

string calculateAnswer(int task, const string &request) {
    istringstream input(request);
    string operation;
    double a, b, answer;

    if (task == 1) {
        if (!(input >> operation >> a >> b)) return "Invalid input.";
        if (operation == "ADD") answer = a + b;
        else if (operation == "SUB") answer = a - b;
        else if (operation == "MUL") answer = a * b;
        else if (operation == "DIV" && b != 0) answer = a / b;
        else return "Invalid operation or division by zero.";
    } else {
        if (!(input >> operation >> a)) return "Invalid input.";
        const double pi = 3.14159265358979323846;
        double radians = a * pi / 180.0;
        if (operation == "SIN") answer = sin(radians);
        else if (operation == "COS") answer = cos(radians);
        else if (operation == "TAN") {
            if (fabs(cos(radians)) < 0.000000001)
                return "TAN is undefined for this angle.";
            answer = tan(radians);
        } else return "Invalid operation.";
    }

    ostringstream output;
    output << fixed << setprecision(4) << "Answer = " << answer;
    return output.str();
}

void runServer(int task) {
    int port = (task == 1) ? 5002 : 5004;
    int client = startServer(port);
    if (client < 0) return;

    string request = receiveRequest(client);
    string answer = calculateAnswer(task, request);
    sendAll(client, answer);
    cout << "Request: " << request << endl;
    cout << answer << endl;
    close(client);
}

void runClient(int task) {
    string ip, operation;
    double a, b;
    int port = (task == 1) ? 5002 : 5004;

    cout << "Enter server IP (127.0.0.1 for same computer): ";
    cin >> ip;
    cout << "Enter operation: ";
    if (task == 1) {
        cout << "(ADD SUB MUL DIV): ";
        cin >> operation;
        cout << "Enter two numbers: ";
        cin >> a >> b;
    } else {
        cout << "(SIN COS TAN): ";
        cin >> operation;
        cout << "Enter angle in degrees: ";
        cin >> a;
    }

    int sock = connectToServer(ip, port);
    if (sock < 0) return;

    ostringstream request;
    if (task == 1) request << operation << " " << a << " " << b;
    else request << operation << " " << a;

    if (!sendAll(sock, request.str())) {
        perror("send"); close(sock); return;
    }
    shutdown(sock, SHUT_WR);

    string reply = receiveRequest(sock);
    cout << "Server result: " << reply << endl;
    close(sock);
}

int main() {
    int task, role;
    cout << "QUESTION 11 - TCP CALCULATOR\n";
    cout << "1. Arithmetic Calculator\n2. Trigonometry Calculator\nEnter choice: ";
    cin >> task;
    cout << "1. Server\n2. Client\nEnter role: ";
    cin >> role;

    if ((task != 1 && task != 2) || (role != 1 && role != 2)) {
        cout << "Invalid choice." << endl;
        return 1;
    }
    if (role == 1) runServer(task);
    else runClient(task);
    return 0;
}
