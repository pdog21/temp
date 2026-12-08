// Arithmetic server — arith_server.cpp
#include <iostream>
#include <sstream>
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
    double x, y, ans = 0;
    char op;
    ss >> x >> op >> y;
    if (op == '+')
        ans = x + y;
    if (op == '-')
        ans = x - y;
    if (op == '*')
        ans = x * y;
    if (op == '/' && y != 0)
        ans = x / y;
    string result = (op == '/' && y == 0)
                        ? "Division by zero"
                        : to_string(ans);
    send(c, result.c_str(), result.size() + 1, 0);
    close(c);
    close(s);
    return 0;
}

// Arithmetic client — arith_client.cpp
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
    string x, op, y;
    cin >> x >> op >> y;
    string msg = x + " " + op + " " + y;
    send(s, msg.c_str(), msg.size() + 1, 0);
    char b[100] = {};
    recv(s, b, sizeof(b), 0);
    cout << "Result: " << b << "\n";
    close(s);
    return 0;
}