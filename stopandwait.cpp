#include <iostream>
using namespace std;
int main()
{
    int n, ack, seq = 0;
    cin >> n;
    for (int i = 0; i < n; i++)
    {
        do
        {
            cout << "Send frame " << i
                 << " seq=" << seq << " ACK(1/0): ";
            cin >> ack;
            if (ack == 0)
                cout << "Timeout: resend\n";
        } while (ack == 0);
        seq = 1 - seq;
    }
    return 0;
}