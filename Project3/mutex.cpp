#include <thread>
#include <iostream>
#include <mutex>

int main() {

    std::mutex mtx; // mutex for critical section
    auto x = 0, y = 100;
    auto print = [&]() {
        for (auto i = 0; i < 1000000; ++i) {
			std::lock_guard<std::mutex> lock(mtx); // lock the mutex for this scope
            if (x + y != 100) {
                std::cout << "Error" << x + y << std::endl;
            }
        }
    };
    auto calc = [&]() {
        for (auto i = 0; i < 1000000; ++i) {
            std::lock_guard<std::mutex> lock(mtx); // lock the mutex for this scope
            ++x;
            --y;
        }
    };

    std::thread t2(print);
    std::thread t(calc);
    // Wait for the thread to finish
    t.join();
    t2.join();

    return 0;
}