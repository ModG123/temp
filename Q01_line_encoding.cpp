#include <iostream>
#include <string>
#include <vector>
using namespace std;

void printSignal(string name, vector<int> signal) {
    cout << name << ": ";
    for (int level : signal) {
        if (level == 1) cout << "+ ";
        else if (level == -1) cout << "- ";
        else cout << "0 ";
    }
    cout << endl;
}

int main() {
    string bits;
    cout << "Enter a bit string (example 10110): ";
    cin >> bits;

    for (char bit : bits) {
        if (bit != '0' && bit != '1') {
            cout << "Please enter only 0 and 1." << endl;
            return 0;
        }
    }

    vector<int> unipolar, polar, nrzi, ami, manchester, differentialManchester;
    int nrziLevel = -1;
    int amiLevel = -1;
    int dmLevel = 1;

    for (char bit : bits) {
        int b = bit - '0';
        unipolar.push_back(b == 1 ? 1 : 0);
        polar.push_back(b == 1 ? 1 : -1);

        // NRZ-I: a 1 causes a transition at the beginning of the bit.
        if (b == 1) nrziLevel = -nrziLevel;
        nrzi.push_back(nrziLevel);

        // Bipolar AMI: each 1 changes polarity; 0 is zero level.
        if (b == 1) {
            amiLevel = -amiLevel;
            ami.push_back(amiLevel);
        } else {
            ami.push_back(0);
        }

        // Manchester: 1 = low-to-high, 0 = high-to-low.
        if (b == 1) {
            manchester.push_back(-1);
            manchester.push_back(1);
        } else {
            manchester.push_back(1);
            manchester.push_back(-1);
        }

        // Differential Manchester: always a middle transition; 0 also
        // has a transition at the start of the bit.
        if (b == 0) dmLevel = -dmLevel;
        differentialManchester.push_back(dmLevel);
        dmLevel = -dmLevel;
        differentialManchester.push_back(dmLevel);
    }

    printSignal("Unipolar NRZ", unipolar);
    printSignal("Polar NRZ-L", polar);
    printSignal("NRZ Inverted (NRZ-I)", nrzi);
    printSignal("Bipolar AMI", ami);
    printSignal("Manchester", manchester);
    printSignal("Differential Manchester", differentialManchester);
    return 0;
}
