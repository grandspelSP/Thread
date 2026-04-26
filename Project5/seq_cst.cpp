#include <iostream>
#include <atomic>
#include <thread>

std::atomic_int a = 0, b = 0;

void f()
{
	a.store(1, std::memory_order_seq_cst);
}

void g()
{
	b.store(1, std::memory_order_seq_cst);
}

int main()
{
	std::thread t(f);
	std::thread t2(g);
	
	std::thread t3([]() {
		int x = a.load(std::memory_order_seq_cst);
		int y = b.load(std::memory_order_seq_cst);
		std::cout << x << "," << y << std::endl;
		});

	std::thread t4([]() {
		int x = a.load(std::memory_order_seq_cst);
		int y = b.load(std::memory_order_seq_cst);
		std::cout << x << "," << y << std::endl;
		});

	t.join();
	t2.join();
	t3.join();
	t4.join();
}