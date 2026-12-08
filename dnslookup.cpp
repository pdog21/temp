// Program — dns_lookup.cpp
#include <iostream>
#include <netdb.h>
#include <arpa/inet.h>
    using namespace std;
int main()
{
    string x;
    cin >> x;
    addrinfo hints{}, *res = nullptr;
    hints.ai_family = AF_INET;
    if (getaddrinfo(x.c_str(), nullptr, &hints, &res) == 0)
    {
        char ip[INET_ADDRSTRLEN];
        auto addr = (sockaddr_in *)res->ai_addr;
        inet_ntop(AF_INET, &addr->sin_addr, ip, sizeof(ip));
        cout << "IP: " << ip << "\n";
        freeaddrinfo(res);
    }
    else
    {
        sockaddr_in a{};
        a.sin_family = AF_INET;
        if (inet_pton(AF_INET, x.c_str(), &a.sin_addr) != 1)
        {
            cout << "Invalid input\n";
            return 1;
        }
        char host[NI_MAXHOST];
        if (getnameinfo((sockaddr *)&a, sizeof(a), host,
                        sizeof(host), nullptr, 0, NI_NAMEREQD) == 0)
            cout << "Hostname: " << host << "\n";
        else
            cout << "No reverse DNS name\n";
    }
    return 0;
}