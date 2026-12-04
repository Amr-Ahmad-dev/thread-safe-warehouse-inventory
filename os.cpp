#include<iostream>
#include<thread>
#include<mutex>
using namespace std;


// Shared warehouse inventory
int stock = 100;

// Mutex to protect the critical section
mutex mtx;

// Thread 1: Add stock
void stockIn() {
for (int i = 0; i < 5; i++) {
mtx.lock();

    int quantity = 10;
    stock += quantity;

    cout << "Stock In: Added " << quantity
         << " items. Current Stock: " << stock << endl;

    mtx.unlock();

    this_thread::sleep_for(chrono::milliseconds(100));
}

}

// Thread 2: Remove stock
void stockOut() {
for (int i = 0; i < 5; i++) {
mtx.lock();

    int quantity = 5;

    if (stock >= quantity) {
        stock -= quantity;

        cout << "Stock Out: Removed " << quantity
             << " items. Current Stock: " << stock << endl;
    }
    else {
        cout << "Not enough stock available!" << endl;
    }

    mtx.unlock();

    this_thread::sleep_for(chrono::milliseconds(100));
}

}

int main() {
// Create two threads
thread t1(stockIn);
thread t2(stockOut);

// Wait for both threads to finish
t1.join();
t2.join();

cout << "\nFinal Warehouse Stock: " << stock << endl;

return 0;

}