#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
using namespace std;

int item = 0;
bool available = false;
mutex m;
condition_variable cv;

void producer() {
    for (int i=1;i<=5;i++) {
        unique_lock<mutex> lock(m);
        cv.wait(lock, [] { return !available; });
        item = i;
        available = true;
        cout << "Produced: " << item << endl;
        cv.notify_all();
    }
}

void consumer() {
    for (int i=1;i<=5;i++) {
        unique_lock<mutex> lock(m);
        cv.wait(lock, [] { return available; });
        cout << "Consumed: " << item << endl;
        available = false;
        cv.notify_all();
    }
}

int main() {
    thread p(producer), c(consumer);
    p.join();
    c.join();
    return 0;
}
