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

        int failed = 0;
        for (int i = base; i <= end; i++) {
            cout << "Sending frame " << i << endl;
            if (!lossUsed && i == lostFrame) {
                cout << "Frame " << i << " is lost. Receiver cannot accept later frames.\n";
                failed = i;
                lossUsed = true;
                break;
            }
            cout << "ACK received for frame " << i << endl;
        }

        if (failed != 0) {
            cout << "Timeout. Go Back N retransmits from frame " << failed
                 << " to frame " << end << ".\n";
            for (int i = failed; i <= end; i++)
                cout << "Retransmitting frame " << i << " - ACK received\n";
        }
        base = end + 1;
    }
    cout << "All frames acknowledged." << endl;
    return 0;
}
