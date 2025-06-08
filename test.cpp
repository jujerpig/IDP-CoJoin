#include <iostream>

class MyClass {
public:
    MyClass() { std::cout << "Default constructor\n"; }

    // 拷贝构造
    MyClass(const MyClass&) { std::cout << "Copy constructor\n"; }
    // 移动构造
    MyClass(MyClass&&) noexcept { std::cout << "Move constructor\n"; }

    // 拷贝赋值
    MyClass& operator=(const MyClass&) {
        std::cout << "Copy assignment\n";
        return *this;
    }
    // 移动赋值
    // MyClass& operator=(MyClass&&) noexcept {
    //     std::cout << "Move assignment\n";
    //     return *this;
    // }

    ~MyClass() { std::cout << "Destructor\n"; }
};

// 返回一个MyClass临时对象
MyClass makeObj() {
    MyClass temp;
    std::cout << "Returning from makeObj\n";
    return temp; // 可能会有RVO优化
}

int main() {
    std::cout << "--- 用现有对象接收返回值 ---\n";
    MyClass a;
    a = makeObj(); // 赋值（看输出是Copy assignment还是Move assignment）

    std::cout << "\n--- 用新对象初始化返回值 ---\n";
    MyClass b = makeObj(); // 构造（看输出是Copy constructor还是Move constructor，或无输出=RVO）

    return 0;
}