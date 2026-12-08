// TCP chat server — tcp_chat_server.cpp
#include <iostream>
#include <string>
#include <thread>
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
    listen(s, 1);
    int c = accept(s, nullptr, nullptr);
    thread receiver([&]()
                    {
 char b[1024];
 int n;
 while ((n = recv(c, b, sizeof(b), 0)) > 0)
 cout << "\nPeer: " << string(b, n) << flush; });
    string msg;
    while (getline(cin, msg))
    {
        send(c, msg.c_str(), msg.size(), 0);
        if (msg == "/quit")
            break;
    }
    shutdown(c, SHUT_RDWR);
    receiver.join();
    close(c);
    close(s);
    return 0;
}

// TCP chat client — tcp_chat_client.cpp
#include <iostream>
#include <string>
#include <thread>
#include <unistd.h>
#include <arpa/inet.h>
    using namespace std;
int main()
{
    int s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);
    connect(s, (sockaddr *)&a, sizeof(a));
    thread receiver([&]()
                    {
 char b[1024];
 int n;
 while ((n = recv(s, b, sizeof(b), 0)) > 0)
 cout << "\nPeer: " << string(b, n) << flush; });
    string msg;
    while (getline(cin, msg))
    {
        send(s, msg.c_str(), msg.size(), 0);
        if (msg == "/quit")
            break;
    }
    shutdown(s, SHUT_RDWR);
    receiver.join();
    close(s);
    return 0;
}