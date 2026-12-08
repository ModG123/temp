#include <iostream>
#include <bitset>
using namespace std;

int main() {
    char ch;
    int code[13] = {0};
    int dataPos[8] = {3, 5, 6, 7, 9, 10, 11, 12};
    int parityPos[4] = {1, 2, 4, 8};

    cout << "Enter one character: ";
    cin >> ch;
    string bits = bitset<8>((unsigned char)ch).to_string();

    for (int i = 0; i < 8; i++) code[dataPos[i]] = bits[i] - '0';

    // Calculate even parity bits.
    for (int p : parityPos) {
        int parity = 0;
        for (int i = 1; i <= 12; i++) {
            if ((i & p) && i != p) parity ^= code[i];
        }
        code[p] = parity;
    }

    cout << "8-bit ASCII data: " << bits << endl;
    cout << "Hamming (12,8) code: ";
    for (int i = 1; i <= 12; i++) cout << code[i];
    cout << endl;

    int errorPos;
    cout << "Enter bit position to flip (0 for no error, 1-12): ";
    cin >> errorPos;
    if (errorPos >= 1 && errorPos <= 12) code[errorPos] ^= 1;

    int syndrome = 0;
    for (int p : parityPos) {
        int parity = 0;
        for (int i = 1; i <= 12; i++) {
            if (i & p) parity ^= code[i];
        }
        if (parity != 0) syndrome += p;
    }

    if (syndrome == 0) {
        cout << "No single-bit error detected." << endl;
    } else if (syndrome <= 12) {
        cout << "Error found at position: " << syndrome << endl;
        code[syndrome] ^= 1;
        cout << "Corrected code: ";
        for (int i = 1; i <= 12; i++) cout << code[i];
        cout << endl;
    } else {
        cout << "Invalid syndrome." << endl;
    }

    string correctedBits;
    for (int p : dataPos) correctedBits += char('0' + code[p]);
    cout << "Corrected 8-bit data: " << correctedBits << endl;
    cout << "Corrected character: " << char(bitset<8>(correctedBits).to_ulong()) << endl;
    return 0;
}
