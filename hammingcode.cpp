#include <iostream>
using namespace std;

int main() {
    int h[8] = {0};
    int d[4];

    cout << "Enter 4 data bits: ";
    for (int i = 0; i < 4; i++)
        cin >> d[i];

    // Place data bits
    h[3] = d[0];
    h[5] = d[1];
    h[6] = d[2];
    h[7] = d[3];

    // Calculate even parity bits
    h[1] = h[3] ^ h[5] ^ h[7];
    h[2] = h[3] ^ h[6] ^ h[7];
    h[4] = h[5] ^ h[6] ^ h[7];

    cout << "Transmitted code: ";
    for (int i = 1; i <= 7; i++)
        cout << h[i];

    // Simulate an error
    int error;
    cout << "\nEnter error position (0 for none): ";
    cin >> error;

    if (error >= 1 && error <= 7)
        h[error] = 1 - h[error];

    // Check parity
    int p1 = h[1] ^ h[3] ^ h[5] ^ h[7];
    int p2 = h[2] ^ h[3] ^ h[6] ^ h[7];
    int p4 = h[4] ^ h[5] ^ h[6] ^ h[7];

    int position = p1 + 2 * p2 + 4 * p4;

    if (position == 0) {
        cout << "No error detected";
    } else {
        cout << "Error at position: " << position;
        h[position] = 1 - h[position];
        cout << "\nError corrected!";
    }

    cout << "\nCorrected code: ";
    for (int i = 1; i <= 7; i++)
        cout << h[i];

    cout << endl;
    return 0;
}