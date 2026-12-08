#include <iostream>
#include <string>
using namespace std;

int main() {
    string bits;
    cout << "Enter binary data: ";
    cin >> bits;

    int level = 1, polarity = 1;

    // 1. Unipolar NRZ
    cout << "\nUnipolar: ";
    for (char b : bits)
        cout << (b == '1' ? "+ " : "0 ");

    // 2. Polar NRZ
    cout << "\nPolar: ";
    for (char b : bits)
        cout << (b == '1' ? "+ " : "- ");

    // 3. NRZ-I
    cout << "\nNRZ-I: ";
    level = 1;
    for (char b : bits) {
        if (b == '1')
            level = -level;

        cout << level << " ";
    }

    // 4. Bipolar AMI
    cout << "\nAMI: ";
    polarity = 1;
    for (char b : bits) {
        if (b == '1') {
            cout << polarity << " ";
            polarity = -polarity;
        }
        else
            cout << "0 ";
    }

    // 5. Manchester
    cout << "\nManchester: ";
    for (char b : bits)
        cout << (b == '1' ? "-+ " : "+- ");

    // 6. Differential Manchester
    cout << "\nDifferential Manchester: ";
    level = 1;

    for (char b : bits) {
        if (b == '0')
            level = -level;

        cout << level;
        level = -level;
        cout << level << " ";
    }

    return 0;
}