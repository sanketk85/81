
#include <iostream>
#include <thread>
#include <mutex>
#include <condition_variable>
#include <vector>
#include <queue>
#include <chrono>
using namespace std;

// Counting Semaphore
class Semaphore {
    int count;
    mutex m;
    condition_variable cv;

public:
    Semaphore(int value) {
        count = value;
    }

    void wait() {
        unique_lock<mutex> lock(m);

        cv.wait(lock, [&]() {
            return count > 0;
        });

        count--;
    }

    void signal() {
        {
            lock_guard<mutex> lock(m);
            count++;
        }

        cv.notify_one();
    }
};

queue<int> buffer;
mutex bufferMutex;
mutex printMutex;

Semaphore *emptySlots;
Semaphore *fullSlots;

int itemNumber = 1;

void producer(int id, int itemsPerProducer) {
    for (int i = 0; i < itemsPerProducer; i++) {

        int item;

        {
            lock_guard<mutex> lock(bufferMutex);
            item = itemNumber++;
        }

        emptySlots->wait();

        {
            lock_guard<mutex> lock(bufferMutex);

            buffer.push(item);

            lock_guard<mutex> outputLock(printMutex);
            cout << "Producer " << id
                 << " produced item " << item
                 << " | Buffer size: " << buffer.size()
                 << endl;
        }

        fullSlots->signal();

        this_thread::sleep_for(chrono::milliseconds(100));
    }
}

void consumer(int id, int itemsToConsume) {
    for (int i = 0; i < itemsToConsume; i++) {

        fullSlots->wait();

        int item;

        {
            lock_guard<mutex> lock(bufferMutex);

            item = buffer.front();
            buffer.pop();

            lock_guard<mutex> outputLock(printMutex);
            cout << "Consumer " << id
                 << " consumed item " << item
                 << " | Buffer size: " << buffer.size()
                 << endl;
        }

        emptySlots->signal();

        this_thread::sleep_for(chrono::milliseconds(150));
    }
}

int main() {
    int bufferSize;
    int producerCount;
    int consumerCount;
    int itemsPerProducer;

    cout << "Enter buffer size: ";
    cin >> bufferSize;

    cout << "Enter number of producers: ";
    cin >> producerCount;

    cout << "Enter number of consumers: ";
    cin >> consumerCount;

    cout << "Enter items per producer: ";
    cin >> itemsPerProducer;

    if (bufferSize <= 0 || producerCount <= 0 ||
        consumerCount <= 0 || itemsPerProducer <= 0) {
        cout << "Invalid input. All values must be positive."
             << endl;
        return 1;
    }

    int totalItems = producerCount * itemsPerProducer;

    emptySlots = new Semaphore(bufferSize);
    fullSlots = new Semaphore(0);

    vector<thread> producers;
    vector<thread> consumers;

    // Distribute items equally among consumers
    int baseItems = totalItems / consumerCount;
    int extraItems = totalItems % consumerCount;

    for (int i = 0; i < consumerCount; i++) {
        int count = baseItems + (i < extraItems ? 1 : 0);

        consumers.push_back(
            thread(consumer, i + 1, count)
        );
    }

    for (int i = 0; i < producerCount; i++) {
        producers.push_back(
            thread(producer, i + 1, itemsPerProducer)
        );
    }

    for (auto &t : producers) {
        t.join();
    }

    for (auto &t : consumers) {
        t.join();
    }

    cout << "\nAll items produced and consumed successfully."
         << endl;

    delete emptySlots;
    delete fullSlots;

    return 0;
}
