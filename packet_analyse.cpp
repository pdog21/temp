// Program — packet_analyse.cpp
#include <iostream>
#include <fstream>
#include <string>
    using namespace std;
int main()
{
    ifstream f("packets.txt");
    if (!f)
    {
        cout << "Export packets.txt first\n";
        return 1;
    }
    string line;
    while (getline(f, line))
    {
        if (line.find("Ethernet II") != string::npos ||
            line.find("Internet Protocol") != string::npos ||
            line.find("Transmission Control Protocol") != string::npos ||
            line.find("User Datagram Protocol") != string::npos ||
            line.find("Source Port:") != string::npos ||
            line.find("Destination Port:") != string::npos)
            cout << line << "\n";
    }
    return 0;
}