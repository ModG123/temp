#include <iostream>
using namespace std;

int main() {
    int total, lostFrame, lostAck;
    cout << "Enter number of frames: ";
    cin >> total;
    cout << "Enter frame number to lose (0 for none): ";
    cin >> lostFrame;
    cout << "Enter ACK number to lose (0 for none): ";
    cin >> lostAck;

    int sequence = 0;
    for (int frame = 1; frame <= total; frame++) {
        bool delivered = false;
        while (!delivered) {
            cout << "Sender sends frame " << frame
                 << " with sequence bit " << sequence << endl;
            if (frame == lostFrame) {
                cout << "Frame " << frame << " was lost. Timeout occurs.\n";
                lostFrame = 0; // lose it only on the first attempt
                continue;
            }

            cout << "Receiver gets frame " << frame << endl;
            if (frame == lostAck) {
                cout << "ACK for frame " << frame << " was lost. Timeout occurs.\n";
                cout << "Sender retransmits the same frame.\n";
                lostAck = 0;
                cout << "Receiver identifies the duplicate using sequence bit "
                     << sequence << " and sends ACK again.\n";
            }
            cout << "ACK received for frame " << frame << endl;
            delivered = true;
        }
        sequence = 1 - sequence;
    }
    cout << "All frames sent successfully." << endl;
    return 0;
}
