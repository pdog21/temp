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
            cout << "Send " << j << "\n";
        if (lost >= i && lost < end)
        {
            cout << "Loss at " << lost << ": Go back\n";
            for (int j = lost; j < end; j++)
                cout << "Resend " << j << "\n";
        }
    }
    return 0;
}