#include <iostream>
#include <algorithm>
using namespace std;
int main()
{
    int n, w, lost;
    cin >> n >> w >> lost;
    for (int i = 0; i < n; i += w)
    {
        int end = min(n, i + w);
        for (int j = i; j < end; j++)
        {
            cout << "Send " << j << "\n";
            if (j != lost)
                cout << "ACK " << j << "\n";
        }
        if (lost >= i && lost < end)
        {
            cout << "Resend only " << lost << "\n";
            cout << "ACK " << lost << "\n";
        }
    }
    return 0;
}