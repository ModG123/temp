#include <iostream>
#include <string>
using namespace std;

string divideCRC(string bits, const string &generator) {
    int n = (int)generator.size();
    for (int i = 0; i <= (int)bits.size() - n; i++) {
        if (bits[i] == '1') {
            for (int j = 0; j < n; j++) {
                bits[i + j] = (bits[i + j] == generator[j]) ? '0' : '1';
            }
        }
    }
    return bits.substr(bits.size() - n + 1);
}

bool validBits(const string &s) {
    if (s.empty()) return false;
    for (char c : s) if (c != '0' && c != '1') return false;
    return true;
}

int main() {
    const string generator = "100000111"; // CRC-8 generator
    string data;
    cout << "Enter data bits (only 0 and 1): ";
    cin >> data;
    if (!validBits(data)) {
        cout << "Invalid input." << endl;
        return 0;
    }

    string padded = data + string(generator.size() - 1, '0');
    string remainder = divideCRC(padded, generator);
    string codeword = data + remainder;
    cout << "CRC remainder: " << remainder << endl;
    cout << "Transmitted codeword: " << codeword << endl;

    string received = codeword;
    int position;
    cout << "Enter position to change (0 for no error, 1 for first bit): ";
    cin >> position;
    if (position >= 1 && position <= (int)received.size()) {
        received[position - 1] = (received[position - 1] == '0') ? '1' : '0';
    }

    string check = divideCRC(received, generator);
    cout << "Received bits: " << received << endl;
    if (check.find('1') == string::npos)
        cout << "No error detected." << endl;
    else
        cout << "Error detected in received data." << endl;
    return 0;
}
