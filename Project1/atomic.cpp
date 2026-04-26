#include <thread>
#include <iostream>

#include <atomic>

int main() {
	std::atomic_int n(0);

	auto add = [&n]() { for (auto i = 0; i < 100000000; ++i)++n; };

	std::thread t(add);
	std::thread t2(add);
	// Wait for the thread to finish
	t.join();
	t2.join();

	std::cout << n << std::endl; // Output may

	return 0;
}