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
    SensorReader* s = new SensorReader();  // 堆对象，只把指针放在栈上
    s->read();
    // 故意不写 delete s;
    delete s;
}

int main() {
    doWork();
    std::cout << "doWork end\n";
    return 0;
}