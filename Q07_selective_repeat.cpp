#include <iostream>
using namespace std;

int main() {
    int total, windowSize, lostFrame;
    cout << "Enter total number of frames: ";
    cin >> total;
    cout << "Enter window size: ";
    cin >> windowSize;
    cout << "Enter one frame number to lose (0 for no loss): ";
    cin >> lostFrame;

    if (total <= 0 || windowSize <= 0) {
        cout << "Enter positive values." << endl;
        return 0;
    }

    int base = 1;
    bool lossUsed = false;
    while (base <= total) {
        int end = base + windowSize - 1;
        if (end > total) end = total;
        cout << "\nSending window: ";
        for (int i = base; i <= end; i++) cout << i << " ";
        cout << endl;

        for (int i = base; i <= end; i++) {
            cout << "Sending frame " << i << endl;
            if (!lossUsed && i == lostFrame) {
                cout << "Frame " << i << " is lost. No ACK for this frame.\n";
                lossUsed = true;
            } else {
                cout << "ACK received for frame " << i << endl;
            }
        }

        if (lossUsed && lostFrame >= base && lostFrame <= end) {
            cout << "Timeout for frame " << lostFrame << ".\n";
            cout << "Only frame " << lostFrame << " is retransmitted.\n";
            cout << "ACK received for retransmitted frame " << lostFrame << endl;
        }
        base = end + 1;
    }
    cout << "All frames acknowledged." << endl;
    return 0;
}
