
#include <iostream>
#include <vector>
#include <limits>
using namespace std;

int main() {

    int p, r;

    cout << "Enter number of processes: ";
    cin >> p;

    cout << "Enter number of resource types: ";
    cin >> r;

    // Input validation
    if (!cin || p <= 0 || r <= 0 ||
        p > 100 || r > 100) {
        cout << "Invalid number of processes or resources."
             << endl;
        return 1;
    }

    vector<vector<int>> allocation(
        p, vector<int>(r)
    );

    vector<vector<int>> maximum(
        p, vector<int>(r)
    );

    vector<vector<int>> need(
        p, vector<int>(r)
    );

    vector<int> available(r);
    vector<int> work(r);
    vector<bool> finish(p, false);
    vector<int> sequence;

    // Allocation Matrix
    cout << "\nEnter allocation matrix:\n";

    for (int i = 0; i < p; i++) {
        for (int j = 0; j < r; j++) {
            cin >> allocation[i][j];

            if (!cin || allocation[i][j] < 0) {
                cout << "Invalid allocation value."
                     << endl;
                return 1;
            }
        }
    }

    // Maximum Matrix
    cout << "\nEnter maximum matrix:\n";

    for (int i = 0; i < p; i++) {
        for (int j = 0; j < r; j++) {
            cin >> maximum[i][j];

            if (!cin || maximum[i][j] < allocation[i][j]) {
                cout << "Invalid maximum demand."
                     << endl;
                return 1;
            }

            need[i][j] =
                maximum[i][j] - allocation[i][j];
        }
    }

    // Available Resources
    cout << "\nEnter available resources:\n";

    for (int j = 0; j < r; j++) {
        cin >> available[j];

        if (!cin || available[j] < 0) {
            cout << "Invalid available resources."
                 << endl;
            return 1;
        }

        work[j] = available[j];
    }

    // Display Need Matrix
    cout << "\nNeed Matrix:\n";

    for (int i = 0; i < p; i++) {
        for (int j = 0; j < r; j++) {
            cout << need[i][j] << "\t";
        }
        cout << endl;
    }

    // Banker's Safety Algorithm
    int completed = 0;

    while (completed < p) {

        bool processFound = false;

        for (int i = 0; i < p; i++) {

            if (finish[i]) {
                continue;
            }

            bool canExecute = true;

            // Check Need <= Work
            for (int j = 0; j < r; j++) {
                if (need[i][j] > work[j]) {
                    canExecute = false;
                    break;
                }
            }

            if (canExecute) {

                // Release allocated resources
                for (int j = 0; j < r; j++) {
                    work[j] += allocation[i][j];
                }

                finish[i] = true;

                sequence.push_back(i);

                completed++;

                processFound = true;
            }
        }

        // No process can execute
        if (!processFound) {
            break;
        }
    }

    // Display Result
    if (completed == p) {

        cout << "\nThe system is in a SAFE state."
             << endl;

        cout << "Safe sequence: ";

        for (int i = 0; i < p; i++) {
            cout << "P" << sequence[i];

            if (i != p - 1) {
                cout << " -> ";
            }
        }

        cout << endl;
    }

    else {

        cout << "\nThe system is in an UNSAFE state."
             << endl;

        cout << "Safe sequence does not exist."
             << endl;
    }

    return 0;
}
