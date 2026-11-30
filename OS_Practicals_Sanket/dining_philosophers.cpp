#include <iostream>
#include <thread>
#include <mutex>
using namespace std;

mutex forks[5];

void philosopher(int id) {
    int left = id;
    int right = (id + 1) % 5;

    // Lock in a consistent order to avoid deadlock
    int first = min(left, right);
    int second = max(left, right);

    lock(forks[first], forks[second]);
    lock_guard<mutex> hold1(forks[first], adopt_lock);
    lock_guard<mutex> hold2(forks[second], adopt_lock);

    cout << "Philosopher " << id << " is eating\n";
}

int main() {
    thread t[5];
    for (int i=0;i<5;i++) t[i] = thread(philosopher, i);
    for (int i=0;i<5;i++) t[i].join();
    return 0;
}
