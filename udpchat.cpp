// UDP chat server — udp_chat_server.cpp
#include <iostream>
#include <string>
#include <thread>
#include <unistd.h>
#include <arpa/inet.h>
using namespace std;
int main()
{
    int s = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in local{}, peer{};
    local.sin_family = AF_INET;
    local.sin_port = htons(9090);
    local.sin_addr.s_addr = INADDR_ANY;
    bind(s, (sockaddr *)&local, sizeof(local));
    peer.sin_family = AF_INET;
    peer.sin_port = htons(9091);
    inet_pton(AF_INET, "127.0.0.1", &peer.sin_addr);
    thread receiver([&]()
                    {
 char b[1024];
 while (true) {
 int n = recvfrom(s, b, sizeof(b), 0, nullptr, nullptr);
 if (n > 0) cout << "\nPeer: " << string(b, n) << flush;
 } });
    string msg;
    while (getline(cin, msg))
    {
        sendto(s, msg.c_str(), msg.size(), 0,
               (sockaddr *)&peer, sizeof(peer));
        if (msg == "/quit")
            break;
    }
    close(s);
    receiver.detach();
    return 0;
}

// UDP chat client — udp_chat_client.cpp
#include <iostream>
#include <string>
#include <thread>
#include <unistd.h>
#include <arpa/inet.h>
    using namespace std;
int main()
{
    int s = socket(AF_INET, SOCK_DGRAM, 0);
    sockaddr_in local{}, peer{};
    local.sin_family = AF_INET;
    local.sin_port = htons(9091);
    local.sin_addr.s_addr = INADDR_ANY;
    bind(s, (sockaddr *)&local, sizeof(local));
    peer.sin_family = AF_INET;
    peer.sin_port = htons(9090);
    inet_pton(AF_INET, "127.0.0.1", &peer.sin_addr);
    thread receiver([&]()
                    {
 char b[1024];
 while (true) {
 int n = recvfrom(s, b, sizeof(b), 0, nullptr, nullptr);
 if (n > 0) cout << "\nPeer: " << string(b, n) << flush;
 } });
    string msg;
    while (getline(cin, msg))
    {
        sendto(s, msg.c_str(), msg.size(), 0,
               (sockaddr *)&peer, sizeof(peer));
        if (msg == "/quit")
            break;
    }
    close(s);
    receiver.detach();
    return 0;
}
