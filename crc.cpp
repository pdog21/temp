#include <iostream>
#include <string>
using namespace std;
string divideCRC(string a, string g)
{
    for (int i = 0; i + (int)g.size() <= (int)a.size(); i++)
    {
        if (a[i] == '1')
        {
            for (int j = 0; j < (int)g.size(); j++)
                a[i + j] = (a[i + j] == g[j] ? '0' : '1');
        }
    }
    return a.substr(a.size() - g.size() + 1);
}
int main()
{
    string data, gen;
    cin >> data >> gen;
    string zeros(gen.size() - 1, '0');
    string crc = divideCRC(data + zeros, gen);
    string code = data + crc;
    cout << "CRC: " << crc << "\n";
    cout << "Codeword: " << code << "\n";
    int error;
    cin >> error;
    if (error >= 0 && error < (int)code.size())
        code[error] = (code[error] == '0' ? '1' : '0');
    string check = divideCRC(code, gen);
    cout << (check.find('1') == string::npos
                 ? "No error detected\n"
                 : "Error detected\n");
    return 0;
}