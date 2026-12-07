#include <iostream>

class SensorReader {
public:
    SensorReader() {
        std::cout << "sensor opened\n";
    }

    ~SensorReader() {
        std::cout << "sensor closed\n";
    }

    void read() {
        std::cout << "reading...\n";
    }
};

void doWork() {
    SensorReader s;   // 栈对象，自动构造
    s.read();
} // 这里 s 离开作用域，自动调用 ~SensorReader()

int main() {
    doWork();
    std::cout << "doWork end\n";
    return 0;
}
