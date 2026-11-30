
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <chrono>
using namespace std;

enum State {
    THINKING,
    HUNGRY,
    EATING
};

class Table {
    int n;

    vector<State> state;

    mutex m;

    vector<condition_variable> self;

    int left(int i) {
        return (i + n - 1) % n;
    }

    int right(int i) {
        return (i + 1) % n;
    }

    // Check whether philosopher i can eat
    void test(int i) {

        if (state[i] == HUNGRY &&
            state[left(i)] != EATING &&
            state[right(i)] != EATING) {

            state[i] = EATING;

            self[i].notify_one();
        }
    }

public:

    Table(int count)
        : n(count),
          state(count, THINKING),
          self(count) {
    }

    void pickup(int i) {
        unique_lock<mutex> lock(m);

        state[i] = HUNGRY;

        cout << "Philosopher " << i + 1
             << " is hungry." << endl;

        test(i);

        self[i].wait(lock, [&]() {
            return state[i] == EATING;
        });

        cout << "Philosopher " << i + 1
             << " starts eating." << endl;
    }

    void putdown(int i) {
        unique_lock<mutex> lock(m);

        state[i] = THINKING;

        cout << "Philosopher " << i + 1
             << " finishes eating." << endl;

        // Check neighboring philosophers
        test(left(i));
        test(right(i));
    }
};

mutex printMutex;

void philosopher(int id, int rounds, Table &table) {

    for (int i = 0; i < rounds; i++) {

        {
            lock_guard<mutex> lock(printMutex);

            cout << "Philosopher " << id
                 << " is thinking." << endl;
        }

        this_thread::sleep_for(
            chrono::milliseconds(200)
        );

        table.pickup(id - 1);

        {
            lock_guard<mutex> lock(printMutex);

            cout << "Philosopher " << id
                 << " is eating." << endl;
        }

        this_thread::sleep_for(
            chrono::milliseconds(200)
        );

        table.putdown(id - 1);
    }

    {
        lock_guard<mutex> lock(printMutex);

        cout << "Philosopher " << id
             << " completed all rounds." << endl;
    }
}

int main() {
    int n;
    int rounds;

    cout << "Enter number of philosophers: ";
    cin >> n;

    cout << "Enter number of eating rounds: ";
    cin >> rounds;

    if (n < 2 || rounds <= 0) {
        cout << "Invalid input. Use at least 2 philosophers "
             << "and 1 round." << endl;
        return 1;
    }

    Table table(n);

    vector<thread> philosophers;

    for (int i = 0; i < n; i++) {
        philosophers.push_back(
            thread(philosopher, i + 1, rounds,
                   ref(table))
        );
    }

    for (auto &t : philosophers) {
        t.join();
    }

    cout << "\nAll philosophers completed eating."
         << endl;

    return 0;
}
