// Server program — hello_server.cpp
#include <iostream>
#include <unistd.h>
#include <arpa/inet.h>
    using namespace std;
int main()
{
    int s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(8080);
    a.sin_addr.s_addr = INADDR_ANY;
    bind(s, (sockaddr *)&a, sizeof(a));
    listen(s, 5);
    cout << "Waiting for client...\n";
    int c = accept(s, nullptr, nullptr);
    char b[100] = {};
    recv(c, b, sizeof(b), 0);
    cout << "Client: " << b << "\n";
    send(c, "Hello client", 13, 0);
    close(c);
    close(s);
    return 0;
}

// Client program — hello_client.cpp
#include <iostream>
#include <unistd.h>
#include <arpa/inet.h>
using namespace std;
int main() {
 int s = socket(AF_INET, SOCK_STREAM, 0);
 sockaddr_in a{};
 a.sin_family = AF_INET;
 a.sin_port = htons(8080);
 inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);
 connect(s, (sockaddr*)&a, sizeof(a));
 send(s, "Hello server", 13, 0);
 char b[100] = {};
 recv(s, b, sizeof(b), 0);
 cout << "Server: " << b << "\n";
 close(s);
 return 0;
}