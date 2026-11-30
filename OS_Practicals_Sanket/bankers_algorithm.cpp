#include <iostream>
using namespace std;

int main() {
    int n = 5, m = 3;
    int alloc[5][3] = {{0,1,0},{2,0,0},{3,0,2},{2,1,1},{0,0,2}};
    int maxm[5][3] = {{7,5,3},{3,2,2},{9,0,2},{2,2,2},{4,3,3}};
    int avail[3] = {3,3,2};
    int need[5][3], finish[5] = {0}, safe[5], count = 0;

    for (int i=0;i<n;i++)
        for (int j=0;j<m;j++)
            need[i][j] = maxm[i][j] - alloc[i][j];

    while (count < n) {
        bool found = false;
        for (int i=0;i<n;i++) {
            if (!finish[i]) {
                int j;
                for (j=0;j<m;j++)
                    if (need[i][j] > avail[j]) break;

                if (j == m) {
                    for (int k=0;k<m;k++) avail[k] += alloc[i][k];
                    safe[count++] = i;
                    finish[i] = 1;
                    found = true;
                }
            }
        }
        if (!found) break;
    }

    if (count == n) {
        cout << "System is in SAFE state\nSafe sequence: ";
        for (int i=0;i<n;i++) cout << "P" << safe[i] << " ";
        cout << endl;
    } else {
        cout << "System is NOT in safe state\n";
    }
    return 0;
}
