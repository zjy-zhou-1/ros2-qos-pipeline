#include <memory>
#include <iostream>

class Motor { 
public: 
    // 构造函数：出生提示
    Motor() { std::cout << "motor created\n"; }
    // 析构函数：死亡提示
    ~Motor() { std::cout << "motor freed\n"; } 
};

int main() {
    std::cout << "--- 测试 unique_ptr ---\n";
    {
        // 使用 make_unique 创建一个独享指针
        std::unique_ptr<Motor> m = std::make_unique<Motor>();
        
        // 下面这行如果取消注释，会编译报错，因为不能拷贝
        // std::unique_ptr<Motor> m2 = m;  
    } // 大括号结束，m 离开作用域，自动释放 "motor freed"

    std::cout << "\n--- 测试 shared_ptr ---\n";
    {
        // 使用 make_shared 创建一个共享指针
        std::shared_ptr<Motor> s1 = std::make_shared<Motor>();
        std::cout << "s1 count: " << s1.use_count() << "\n"; // 此时只有 s1 指着，计数是 1
        
        // 拷贝给 s2
        std::shared_ptr<Motor> s2 = s1; 
        std::cout << "s2 count: " << s1.use_count() << "\n"; // s1 和 s2 都指着，计数变 2
        
    } // 大括号结束，s2 先销毁（计数变1），s1 再销毁（计数变0，触发释放）
    
    std::cout << "\n--- 程序结束 ---\n";
    return 0;
}