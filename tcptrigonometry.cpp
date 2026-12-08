// Trigonometry server — trig_server.cpp
#include <iostream>
#include <sstream>
#include <cmath>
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
    char b[100] = {};
    recv(c, b, sizeof(b), 0);
    stringstream ss(b);
    string op;
    double deg;
    ss >> op >> deg;
    double rad = deg * acos(-1) / 180.0;
    double ans = 0;
    if (op == "sin")
        ans = sin(rad);
    else if (op == "cos")
        ans = cos(rad);
    else if (op == "tan")
        ans = tan(rad);
    string result = to_string(ans);
    send(c, result.c_str(), result.size() + 1, 0);
    close(c);
    close(s);
    return 0;
}

// Trigonometry client — trig_client.cpp
#include <iostream>
#include <string>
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
    string op, deg;
    cin >> op >> deg;
    string msg = op + " " + deg;
    send(s, msg.c_str(), msg.size() + 1, 0);
    char b[100] = {};
    recv(s, b, sizeof(b), 0);
    cout << "Result: " << b << "\n";
    close(s);
    return 0;
}