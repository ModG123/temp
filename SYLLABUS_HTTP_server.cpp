#include <iostream>
#include <string>
#include <cstring>
#include <arpa/inet.h>
#include <sys/socket.h>
#include <unistd.h>
using namespace std;

int main() {
    int server = socket(AF_INET, SOCK_STREAM, 0);
    if (server < 0) { perror("socket"); return 1; }
    sockaddr_in address{}; address.sin_family = AF_INET;
    address.sin_port = htons(8080); address.sin_addr.s_addr = INADDR_ANY;
    int option = 1; setsockopt(server, SOL_SOCKET, SO_REUSEADDR, &option, sizeof(option));
    if (bind(server, (sockaddr*)&address, sizeof(address)) < 0) { perror("bind"); return 1; }
    if (listen(server, 5) < 0) { perror("listen"); return 1; }
    cout << "Open browser at http://127.0.0.1:8080/" << endl;

    while (true) {
        int client = accept(server, nullptr, nullptr);
        if (client < 0) continue;
        char buffer[2048] = {0};
        int n = recv(client, buffer, sizeof(buffer) - 1, 0);
        string request = n > 0 ? string(buffer, n) : "";
        cout << request << endl;
        bool home = request.find("GET / ") != string::npos;
        string body = home ? "<html><body><h2>Hello from my C++ HTTP server</h2></body></html>"
                           : "<html><body><h2>404 - Page not found</h2></body></html>";
        string status = home ? "200 OK" : "404 Not Found";
        string response = "HTTP/1.1 " + status + "\r\n";
        response += "Content-Type: text/html\r\n";
        response += "Content-Length: " + to_string(body.size()) + "\r\n";
        response += "Connection: close\r\n\r\n" + body;
        send(client, response.c_str(), response.size(), 0);
        close(client);
    }
    close(server);
    return 0;
}
