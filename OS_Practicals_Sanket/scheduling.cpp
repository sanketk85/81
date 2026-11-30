#include <iostream>
using namespace std;

int main() {
    int n, bt[20], wt[20], tat[20];
    cout << "Enter number of processes: ";
    cin >> n;

    for (int i=0;i<n;i++) {
        cout << "Burst time for P" << i+1 << ": ";
        cin >> bt[i];
    }

    wt[0] = 0;
    for (int i=1;i<n;i++) wt[i] = wt[i-1] + bt[i-1];

    float avgWT = 0, avgTAT = 0;
    cout << "\nProcess\tBT\tWT\tTAT\n";
    for (int i=0;i<n;i++) {
        tat[i] = wt[i] + bt[i];
        cout << "P" << i+1 << "\t" << bt[i] << "\t"
             << wt[i] << "\t" << tat[i] << endl;
        avgWT += wt[i];
        avgTAT += tat[i];
    }

    cout << "Average waiting time: " << avgWT/n << endl;
    cout << "Average turnaround time: " << avgTAT/n << endl;
    return 0;
}
