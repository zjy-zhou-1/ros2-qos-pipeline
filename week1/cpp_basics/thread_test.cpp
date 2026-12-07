#include <iostream>
#include <thread>
#include <mutex>

int counter = 0;
std::mutex mtx; // 这是一把锁

void addOneThousandTimes(bool useLock) {
    for (int i = 0; i < 100000; i++) {
        if (useLock) {
            // 加锁：lock_guard 是个栈对象，作用域结束时它自动析构，等于自动解锁！
            std::lock_guard<std::mutex> lock(mtx); 
            counter++;
        } else {
            // 不加锁：直接干
            counter++;
        }
    }
}

int main() {
    // 1. 不加锁的情况
    counter = 0;
    std::thread t1(addOneThousandTimes, false);
    std::thread t2(addOneThousandTimes, false);
    t1.join(); // 等 t1 跑完
    t2.join(); // 等 t2 跑完
    std::cout << "不加锁的结果 (应该是200000，但其实会少): " << counter << "\n";

    // 2. 加锁的情况
    counter = 0;
    std::thread t3(addOneThousandTimes, true);
    std::thread t4(addOneThousandTimes, true);
    t3.join();
    t4.join();
    std::cout << "加锁的结果 (稳稳的200000): " << counter << "\n";

    return 0;
}