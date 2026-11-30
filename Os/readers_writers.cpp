
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <chrono>
using namespace std;

class ReadWriteMonitor {
    mutex m;
    condition_variable cv;

    int activeReaders = 0;
    int waitingWriters = 0;

    bool writerActive = false;

public:

    void startRead(int id) {
        unique_lock<mutex> lock(m);

        cv.wait(lock, [&]() {
            return !writerActive && waitingWriters == 0;
        });

        activeReaders++;

        cout << "Reader " << id << " started reading."
             << endl;
    }

    void endRead(int id) {
        unique_lock<mutex> lock(m);

        activeReaders--;

        cout << "Reader " << id << " finished reading."
             << endl;

        if (activeReaders == 0) {
            cv.notify_all();
        }
    }

    void startWrite(int id) {
        unique_lock<mutex> lock(m);

        waitingWriters++;

        cv.wait(lock, [&]() {
            return !writerActive && activeReaders == 0;
        });

        waitingWriters--;
        writerActive = true;

        cout << "Writer " << id << " started writing."
             << endl;
    }

    void endWrite(int id) {
        unique_lock<mutex> lock(m);

        writerActive = false;

        cout << "Writer " << id << " finished writing."
             << endl;

        cv.notify_all();
    }
};

int sharedData = 0;

ReadWriteMonitor monitor;

mutex printMutex;

void reader(int id, int operations) {
    for (int i = 0; i < operations; i++) {

        monitor.startRead(id);

        int value = sharedData;

        {
            lock_guard<mutex> lock(printMutex);

            cout << "Reader " << id
                 << " read value: " << value
                 << endl;
        }

        this_thread::sleep_for(
            chrono::milliseconds(100)
        );

        monitor.endRead(id);

        this_thread::sleep_for(
            chrono::milliseconds(100)
        );
    }
}

void writer(int id, int operations) {
    for (int i = 0; i < operations; i++) {

        monitor.startWrite(id);

        sharedData++;

        {
            lock_guard<mutex> lock(printMutex);

            cout << "Writer " << id
                 << " updated value to: "
                 << sharedData << endl;
        }

        this_thread::sleep_for(
            chrono::milliseconds(150)
        );

        monitor.endWrite(id);

        this_thread::sleep_for(
            chrono::milliseconds(100)
        );
    }
}

int main() {
    int readerCount;
    int writerCount;
    int operations;

    cout << "Enter number of readers: ";
    cin >> readerCount;

    cout << "Enter number of writers: ";
    cin >> writerCount;

    cout << "Enter operations per reader/writer: ";
    cin >> operations;

    if (readerCount < 0 || writerCount < 0 ||
        operations <= 0 ||
        (readerCount == 0 && writerCount == 0)) {

        cout << "Invalid input." << endl;
        return 1;
    }

    vector<thread> readers;
    vector<thread> writers;

    for (int i = 0; i < readerCount; i++) {
        readers.push_back(
            thread(reader, i + 1, operations)
        );
    }

    for (int i = 0; i < writerCount; i++) {
        writers.push_back(
            thread(writer, i + 1, operations)
        );
    }

    for (auto &t : readers) {
        t.join();
    }

    for (auto &t : writers) {
        t.join();
    }

    cout << "\nFinal shared data value: "
         << sharedData << endl;

    return 0;
}
