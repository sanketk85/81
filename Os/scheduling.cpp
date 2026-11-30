#include <iostream>
#include <vector>
#include <queue>
#include <iomanip>
#include <algorithm>

using namespace std;


// ============================================================
// FCFS
// ============================================================

void FCFS()
{
    int n;

    cout << "\nEnter number of processes: ";
    cin >> n;

    vector<int> pid(n), at(n), bt(n), ct(n), tat(n), wt(n);

    // Input
    for (int i = 0; i < n; i++)
    {
        pid[i] = i + 1;

        cout << "Enter Arrival Time for P" << pid[i] << ": ";
        cin >> at[i];

        cout << "Enter Burst Time for P" << pid[i] << ": ";
        cin >> bt[i];
    }

    // Sort according to Arrival Time
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = 0; j < n - i - 1; j++)
        {
            if (at[j] > at[j + 1])
            {
                swap(at[j], at[j + 1]);
                swap(bt[j], bt[j + 1]);
                swap(pid[j], pid[j + 1]);
            }
        }
    }

    int currentTime = 0;
    float totalWT = 0;
    float totalTAT = 0;

    // FCFS Calculation
    for (int i = 0; i < n; i++)
    {
        if (currentTime < at[i])
        {
            currentTime = at[i];
        }

        currentTime = currentTime + bt[i];

        ct[i] = currentTime;

        tat[i] = ct[i] - at[i];

        wt[i] = tat[i] - bt[i];

        totalWT += wt[i];
        totalTAT += tat[i];
    }

    // Output
    cout << "\nProcess\tAT\tBT\tCT\tTAT\tWT\n";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << pid[i] << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << endl;
    }

    cout << "\nAverage Waiting Time = "
         << totalWT / n << endl;

    cout << "Average Turnaround Time = "
         << totalTAT / n << endl;
}


// ============================================================
// SJF NON-PREEMPTIVE
// ============================================================

void SJF_NonPreemptive()
{
    int n;

    cout << "\nEnter number of processes: ";
    cin >> n;

    vector<int> pid(n), at(n), bt(n), ct(n), tat(n), wt(n);
    vector<bool> completed(n, false);

    // Input
    for (int i = 0; i < n; i++)
    {
        pid[i] = i + 1;

        cout << "Enter Arrival Time for P" << pid[i] << ": ";
        cin >> at[i];

        cout << "Enter Burst Time for P" << pid[i] << ": ";
        cin >> bt[i];
    }

    int currentTime = 0;
    int completedCount = 0;

    float totalWT = 0;
    float totalTAT = 0;

    while (completedCount < n)
    {
        int shortest = -1;
        int minBT = 999999;

        // Find shortest burst among arrived processes
        for (int i = 0; i < n; i++)
        {
            if (!completed[i] && at[i] <= currentTime)
            {
                if (bt[i] < minBT)
                {
                    minBT = bt[i];
                    shortest = i;
                }
            }
        }

        // CPU idle
        if (shortest == -1)
        {
            currentTime++;
            continue;
        }

        // Execute process completely
        currentTime += bt[shortest];

        ct[shortest] = currentTime;

        tat[shortest] = ct[shortest] - at[shortest];

        wt[shortest] = tat[shortest] - bt[shortest];

        totalWT += wt[shortest];
        totalTAT += tat[shortest];

        completed[shortest] = true;
        completedCount++;
    }

    // Output
    cout << "\nProcess\tAT\tBT\tCT\tTAT\tWT\n";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << pid[i] << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << endl;
    }

    cout << "\nAverage Waiting Time = "
         << totalWT / n << endl;

    cout << "Average Turnaround Time = "
         << totalTAT / n << endl;
}


// ============================================================
// SJF PREEMPTIVE / SRTF
// ============================================================

void SJF_Preemptive()
{
    int n;

    cout << "\nEnter number of processes: ";
    cin >> n;

    vector<int> pid(n), at(n), bt(n), rt(n);
    vector<int> ct(n), tat(n), wt(n);

    // Input
    for (int i = 0; i < n; i++)
    {
        pid[i] = i + 1;

        cout << "Enter Arrival Time for P" << pid[i] << ": ";
        cin >> at[i];

        cout << "Enter Burst Time for P" << pid[i] << ": ";
        cin >> bt[i];

        rt[i] = bt[i];
    }

    int currentTime = 0;
    int completedCount = 0;

    float totalWT = 0;
    float totalTAT = 0;

    while (completedCount < n)
    {
        int shortest = -1;
        int minRT = 999999;

        // Find shortest remaining time
        for (int i = 0; i < n; i++)
        {
            if (at[i] <= currentTime && rt[i] > 0)
            {
                if (rt[i] < minRT)
                {
                    minRT = rt[i];
                    shortest = i;
                }
            }
        }

        // CPU idle
        if (shortest == -1)
        {
            currentTime++;
            continue;
        }

        // Execute for 1 unit
        rt[shortest]--;
        currentTime++;

        // Process completed
        if (rt[shortest] == 0)
        {
            completedCount++;

            ct[shortest] = currentTime;

            tat[shortest] = ct[shortest] - at[shortest];

            wt[shortest] = tat[shortest] - bt[shortest];

            totalWT += wt[shortest];
            totalTAT += tat[shortest];
        }
    }

    // Output
    cout << "\nProcess\tAT\tBT\tCT\tTAT\tWT\n";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << pid[i] << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << endl;
    }

    cout << "\nAverage Waiting Time = "
         << totalWT / n << endl;

    cout << "Average Turnaround Time = "
         << totalTAT / n << endl;
}


// ============================================================
// PRIORITY NON-PREEMPTIVE
// Smaller priority number = Higher priority
// ============================================================

void Priority_NonPreemptive()
{
    int n;

    cout << "\nEnter number of processes: ";
    cin >> n;

    vector<int> pid(n), at(n), bt(n), priority(n);
    vector<int> ct(n), tat(n), wt(n);
    vector<bool> completed(n, false);

    // Input
    for (int i = 0; i < n; i++)
    {
        pid[i] = i + 1;

        cout << "Enter Arrival Time for P" << pid[i] << ": ";
        cin >> at[i];

        cout << "Enter Burst Time for P" << pid[i] << ": ";
        cin >> bt[i];

        cout << "Enter Priority for P" << pid[i] << ": ";
        cin >> priority[i];
    }

    int currentTime = 0;
    int completedCount = 0;

    float totalWT = 0;
    float totalTAT = 0;

    while (completedCount < n)
    {
        int highest = -1;
        int highestPriority = 999999;

        // Find highest priority process
        for (int i = 0; i < n; i++)
        {
            if (!completed[i] && at[i] <= currentTime)
            {
                if (priority[i] < highestPriority)
                {
                    highestPriority = priority[i];
                    highest = i;
                }
            }
        }

        // CPU idle
        if (highest == -1)
        {
            currentTime++;
            continue;
        }

        // Execute completely
        currentTime += bt[highest];

        ct[highest] = currentTime;

        tat[highest] = ct[highest] - at[highest];

        wt[highest] = tat[highest] - bt[highest];

        totalWT += wt[highest];
        totalTAT += tat[highest];

        completed[highest] = true;
        completedCount++;
    }

    // Output
    cout << "\nProcess\tAT\tBT\tPriority\tCT\tTAT\tWT\n";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << pid[i] << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << priority[i] << "\t\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << endl;
    }

    cout << "\nAverage Waiting Time = "
         << totalWT / n << endl;

    cout << "Average Turnaround Time = "
         << totalTAT / n << endl;
}


// ============================================================
// PRIORITY PREEMPTIVE
// Smaller priority number = Higher priority
// ============================================================

void Priority_Preemptive()
{
    int n;

    cout << "\nEnter number of processes: ";
    cin >> n;

    vector<int> pid(n), at(n), bt(n), priority(n);
    vector<int> rt(n), ct(n), tat(n), wt(n);

    // Input
    for (int i = 0; i < n; i++)
    {
        pid[i] = i + 1;

        cout << "Enter Arrival Time for P" << pid[i] << ": ";
        cin >> at[i];

        cout << "Enter Burst Time for P" << pid[i] << ": ";
        cin >> bt[i];

        cout << "Enter Priority for P" << pid[i] << ": ";
        cin >> priority[i];

        rt[i] = bt[i];
    }

    int currentTime = 0;
    int completedCount = 0;

    float totalWT = 0;
    float totalTAT = 0;

    while (completedCount < n)
    {
        int highest = -1;
        int highestPriority = 999999;

        // Find highest priority process
        for (int i = 0; i < n; i++)
        {
            if (at[i] <= currentTime && rt[i] > 0)
            {
                if (priority[i] < highestPriority)
                {
                    highestPriority = priority[i];
                    highest = i;
                }
            }
        }

        // CPU idle
        if (highest == -1)
        {
            currentTime++;
            continue;
        }

        // Execute for 1 unit
        rt[highest]--;
        currentTime++;

        // Process completed
        if (rt[highest] == 0)
        {
            completedCount++;

            ct[highest] = currentTime;

            tat[highest] = ct[highest] - at[highest];

            wt[highest] = tat[highest] - bt[highest];

            totalWT += wt[highest];
            totalTAT += tat[highest];
        }
    }

    // Output
    cout << "\nProcess\tAT\tBT\tPriority\tCT\tTAT\tWT\n";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << pid[i] << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << priority[i] << "\t\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << endl;
    }

    cout << "\nAverage Waiting Time = "
         << totalWT / n << endl;

    cout << "Average Turnaround Time = "
         << totalTAT / n << endl;
}


// ============================================================
// ROUND ROBIN
// ============================================================

void RoundRobin()
{
    int n, timeQuantum;

    cout << "\nEnter number of processes: ";
    cin >> n;

    vector<int> pid(n), at(n), bt(n), rt(n);
    vector<int> ct(n), tat(n), wt(n);

    // Input
    for (int i = 0; i < n; i++)
    {
        pid[i] = i + 1;

        cout << "Enter Arrival Time and Burst Time for P"
             << pid[i] << ": ";

        cin >> at[i] >> bt[i];

        rt[i] = bt[i];
    }

    cout << "Enter Time Quantum: ";
    cin >> timeQuantum;

    // Sort by arrival time
    for (int i = 0; i < n - 1; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            if (at[i] > at[j])
            {
                swap(at[i], at[j]);
                swap(bt[i], bt[j]);
                swap(rt[i], rt[j]);
                swap(pid[i], pid[j]);
            }
        }
    }

    queue<int> q;

    int currentTime = 0;
    int completed = 0;
    int nextProcess = 0;

    // Add processes that have arrived
    while (nextProcess < n &&
           at[nextProcess] <= currentTime)
    {
        q.push(nextProcess);
        nextProcess++;
    }

    while (completed < n)
    {
        // CPU idle
        if (q.empty())
        {
            currentTime = at[nextProcess];

            while (nextProcess < n &&
                   at[nextProcess] <= currentTime)
            {
                q.push(nextProcess);
                nextProcess++;
            }
        }

        int index = q.front();
        q.pop();

        // Execute for time quantum
        int executionTime =
            min(timeQuantum, rt[index]);

        currentTime += executionTime;

        rt[index] -= executionTime;

        // Add newly arrived processes
        while (nextProcess < n &&
               at[nextProcess] <= currentTime)
        {
            q.push(nextProcess);
            nextProcess++;
        }

        // Process completed
        if (rt[index] == 0)
        {
            ct[index] = currentTime;
            completed++;
        }
        else
        {
            // Put back into ready queue
            q.push(index);
        }
    }

    double totalWT = 0;
    double totalTAT = 0;

    // Calculate TAT and WT
    for (int i = 0; i < n; i++)
    {
        tat[i] = ct[i] - at[i];

        wt[i] = tat[i] - bt[i];

        totalWT += wt[i];
        totalTAT += tat[i];
    }

    // Output
    cout << "\nProcess\tAT\tBT\tCT\tTAT\tWT\n";

    for (int i = 0; i < n; i++)
    {
        cout << "P" << pid[i] << "\t"
             << at[i] << "\t"
             << bt[i] << "\t"
             << ct[i] << "\t"
             << tat[i] << "\t"
             << wt[i] << endl;
    }

    cout << fixed << setprecision(2);

    cout << "\nAverage Waiting Time = "
         << totalWT / n << endl;

    cout << "Average Turnaround Time = "
         << totalTAT / n << endl;
}


// ============================================================
// MAIN MENU
// ============================================================

int main()
{
    int choice;

    do
    {
        cout << "\n====================================";
        cout << "\n      CPU SCHEDULING ALGORITHMS";
        cout << "\n====================================";

        cout << "\n1. FCFS";
        cout << "\n2. SJF Non-Preemptive";
        cout << "\n3. SJF Preemptive (SRTF)";
        cout << "\n4. Priority Non-Preemptive";
        cout << "\n5. Priority Preemptive";
        cout << "\n6. Round Robin";
        cout << "\n7. Exit";

        cout << "\n\nEnter your choice: ";
        cin >> choice;

        switch (choice)
        {
            case 1:
                cout << "\n--- FCFS Scheduling ---\n";
                FCFS();
                break;

            case 2:
                cout << "\n--- SJF Non-Preemptive Scheduling ---\n";
                SJF_NonPreemptive();
                break;

            case 3:
                cout << "\n--- SJF Preemptive / SRTF Scheduling ---\n";
                SJF_Preemptive();
                break;

            case 4:
                cout << "\n--- Priority Non-Preemptive Scheduling ---\n";
                Priority_NonPreemptive();
                break;

            case 5:
                cout << "\n--- Priority Preemptive Scheduling ---\n";
                Priority_Preemptive();
                break;

            case 6:
                cout << "\n--- Round Robin Scheduling ---\n";
                RoundRobin();
                break;

            case 7:
                cout << "\nProgram terminated.\n";
                break;

            default:
                cout << "\nInvalid choice! Please try again.\n";
        }

    } while (choice != 7);

    return 0;
}