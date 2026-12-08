#include <iostream>
#include <string>
#include <cstring>
#include <netdb.h>
#include <arpa/inet.h>
#include <sys/socket.h>
using namespace std;

int main() {
    string input;
    cout << "Enter a domain name or IPv4 address: ";
    cin >> input;

    sockaddr_in address{};
    address.sin_family = AF_INET;
    if (inet_pton(AF_INET, input.c_str(), &address.sin_addr) == 1) {
        char host[NI_MAXHOST];
        int result = getnameinfo((sockaddr*)&address, sizeof(address),
                                 host, sizeof(host), nullptr, 0, NI_NAMEREQD);
        if (result == 0) cout << "Host name: " << host << endl;
        else cout << "Reverse DNS name was not found for this IP." << endl;
    } else {
        addrinfo hints{}, *list = nullptr;
        hints.ai_family = AF_UNSPEC;
        hints.ai_socktype = SOCK_STREAM;
        int result = getaddrinfo(input.c_str(), nullptr, &hints, &list);
        if (result != 0) {
            cout << "DNS lookup failed: " << gai_strerror(result) << endl;
            return 1;
        }
        cout << "IP addresses for " << input << ":" << endl;
        for (addrinfo *p = list; p != nullptr; p = p->ai_next) {
            char ip[INET6_ADDRSTRLEN];
            void *addressPtr = nullptr;
            if (p->ai_family == AF_INET)
                addressPtr = &((sockaddr_in*)p->ai_addr)->sin_addr;
            else if (p->ai_family == AF_INET6)
                addressPtr = &((sockaddr_in6*)p->ai_addr)->sin6_addr;
            if (addressPtr && inet_ntop(p->ai_family, addressPtr, ip, sizeof(ip)))
                cout << ip << endl;
        }
        freeaddrinfo(list);
    }
    return 0;
}
