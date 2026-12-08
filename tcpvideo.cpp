// Video receiver — video_server.cpp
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
    ofstream f("received.mp4", ios::binary);
    char b[4096];
    int n;
    while ((n = recv(c, b, sizeof(b), 0)) > 0)
        f.write(b, n);
    cout << "Video received\n";
    f.close();
    close(c);
    close(s);
}

// Video sender — video_client.cpp
#include <iostream>
#include <fstream>
#include <unistd.h>
#include <arpa/inet.h>
    using namespace std;
int main()
{
    ifstream f("clip.mp4", ios::binary);
    if (!f)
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
    char b[4096];
    while (f.read(b, sizeof(b)) || f.gcount() > 0)
        send(s, b, f.gcount(), 0);
    shutdown(s, SHUT_WR);
    cout << "Video sent\n";
    f.close();
    close(s);
}