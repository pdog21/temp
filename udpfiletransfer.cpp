// 1. Receiver program – udp_receiver.cpp
#include <iostream>
#include <fstream>
#include <string>
#include <unistd.h>
#include <arpa/inet.h>
using namespace std;

int main() {
    int s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{}, client{};
    server.sin_family = AF_INET;
    server.sin_port = htons(9090);
    server.sin_addr.s_addr = INADDR_ANY;

    bind(s, (sockaddr*)&server, sizeof(server));

    cout << "Waiting for file...\n";

    char buffer[1024];
    socklen_t len = sizeof(client);

    // Receive filename first
    int n = recvfrom(s, buffer, sizeof(buffer), 0,
                     (sockaddr*)&client, &len);

    if (n <= 0) {
        cout << "Filename not received\n";
        close(s);
        return 1;
    }

    string name(buffer, n);
    ofstream file("received_" + name, ios::binary);

    // Receive file data
    while (true) {
        n = recvfrom(s, buffer, sizeof(buffer), 0,
                     (sockaddr*)&client, &len);

        if (n <= 0)
            break;

        file.write(buffer, n);
    }

    cout << "File received successfully!\n";

    file.close();
    close(s);

    return 0;
}


// 2. Sender program – udp_sender.cpp
#include <iostream>
#include <fstream>
#include <string>
#include <unistd.h>
#include <arpa/inet.h>
using namespace std;

int main() {
    string name;

    cout << "Enter filename: ";
    cin >> name;

    ifstream file(name, ios::binary);

    if (!file) {
        cout << "File not found!\n";
        return 1;
    }

    int s = socket(AF_INET, SOCK_DGRAM, 0);

    sockaddr_in server{};
    server.sin_family = AF_INET;
    server.sin_port = htons(9090);
    inet_pton(AF_INET, "127.0.0.1", &server.sin_addr);

    // Send filename
    sendto(s, name.c_str(), name.size(), 0,
           (sockaddr*)&server, sizeof(server));

    char buffer[1024];

    // Send file data
    while (file.read(buffer, sizeof(buffer)) || file.gcount() > 0) {
        sendto(s, buffer, file.gcount(), 0,
               (sockaddr*)&server, sizeof(server));
    }

    // Send empty datagram to indicate end
    sendto(s, "", 0, 0,
           (sockaddr*)&server, sizeof(server));

    cout << "File sent successfully!\n";

    file.close();
    close(s);

    return 0;
}