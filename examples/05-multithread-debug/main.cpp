#include <iostream>
#include <thread>
#include <vector>
#include <mutex>
#include <atomic>

std::mutex mtx;
std::atomic<int> counter(0);

void increment(int id, int iterations) {
    for (int i = 0; i < iterations; i++) {
        std::lock_guard<std::mutex> lock(mtx);
        counter++;
        if (i % 1000 == 0) {
            std::cout << "Thread " << id << " iteration " << i << std::endl;
        }
    }
}

void buggy_function() {
    // 故意制造一个死锁
    static std::mutex mutex1;
    static std::mutex mutex2;

    std::lock_guard<std::mutex> lock1(mutex1);
    std::lock_guard<std::mutex> lock2(mutex2);

    std::cout << "Acquired both locks" << std::endl;
}

int main() {
    std::cout << "Starting multithreaded program..." << std::endl;

    std::vector<std::thread> threads;

    for (int i = 0; i < 4; i++) {
        threads.push_back(std::thread(increment, i, 5000));
    }

    for (auto& t : threads) {
        t.join();
    }

    std::cout << "Final counter: " << counter << std::endl;

    // 注意：这个函数会导致死锁，注释掉才能正常结束
    // buggy_function();

    return 0;
}
