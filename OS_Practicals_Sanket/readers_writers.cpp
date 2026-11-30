#include <iostream>
#include <thread>
#include <mutex>
#include <shared_mutex>
using namespace std;

int dataValue = 0;
shared_mutex rwLock;

void reader(int id) {
    shared_lock<shared_mutex> lock(rwLock);
    cout << "Reader " << id << " reads: " << dataValue << endl;
}

void writer(int id) {
    unique_lock<shared_mutex> lock(rwLock);
    dataValue++;
    cout << "Writer " << id << " writes: " << dataValue << endl;
}

int main() {
    thread r1(reader, 1), w1(writer, 1), r2(reader, 2);
    r1.join();
    w1.join();
    r2.join();
    return 0;
}
