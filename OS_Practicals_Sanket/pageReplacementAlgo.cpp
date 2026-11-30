#include <iostream>
using namespace std;

int main() {
    int n, f;
    cout << "Enter number of pages: ";
    cin >> n;
    int pages[100];
    cout << "Enter page reference string: ";
    for (int i=0;i<n;i++) cin >> pages[i];
    cout << "Enter number of frames: ";
    cin >> f;

    int frame[20], faults = 0, next = 0;
    for (int i=0;i<f;i++) frame[i] = -1;

    for (int i=0;i<n;i++) {
        bool hit = false;
        for (int j=0;j<f;j++)
            if (frame[j] == pages[i]) hit = true;

        if (!hit) {
            frame[next] = pages[i];
            next = (next + 1) % f;
            faults++;
        }

        cout << "Page " << pages[i] << ": ";
        for (int j=0;j<f;j++)
            if (frame[j] == -1) cout << "- ";
            else cout << frame[j] << " ";
        cout << (hit ? " HIT" : " FAULT") << endl;
    }

    cout << "Total page faults = " << faults << endl;
    return 0;
}
