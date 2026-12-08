// Receiver / server — file_server.cpp
#include <iostream>
#include <fstream>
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
    int c = accept(s, nullptr, nullptr);
    ofstream out("received.txt", ios::binary);
    char b[1024];
    int n;
    while ((n = recv(c, b, sizeof(b), 0)) > 0)
        out.write(b, n);
    cout << "File received\n";
    out.close();
    close(c);
    close(s);
    return 0;
}

// Sender / client — file_client.cpp
#include <iostream>
#include <fstream>
#include <unistd.h>
#include <arpa/inet.h>
         using namespace std;
int main()
{
    ifstream in("sample.txt", ios::binary);
    if (!in)
    {
        cout << "File not found\n";
        return 1;
    }
    int s = socket(AF_INET, SOCK_STREAM, 0);
    sockaddr_in a{};
    a.sin_family = AF_INET;
    a.sin_port = htons(8080);
    inet_pton(AF_INET, "127.0.0.1", &a.sin_addr);
    connect(s, (sockaddr *)&a, sizeof(a));
    char b[1024];
    while (in.read(b, sizeof(b)) || in.gcount() > 0)
        send(s, b, in.gcount(), 0);
    shutdown(s, SHUT_WR);
    cout << "File sent\n";
    in.close();
    close(s);
    return 0;
}