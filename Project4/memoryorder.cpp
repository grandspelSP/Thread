// https://yamasa.hatenablog.jp/entry/20090816/1250446250
// https://silight.hatenablog.jp/entry/2014/10/13/164915

#include <iostream>
#include <atomic>
#include <thread>

int data;

std::atomic<bool> ready(false);

void f()
{
	while (/*!ready.load(std::memory_order_acquire)*/!ready) {
	}

	std::cout << data << std::endl;   // (2)
}

void g()
{
	data = 3;   // (1)
	//ready.store(true, std::memory_order_release);
	ready = true;
}

int main()
{
	std::thread t(f);
	std::thread t2(g);

	t.join();
	t2.join();
}