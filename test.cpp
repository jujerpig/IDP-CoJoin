#include <iostream>
#include <memory>

struct Base {
    virtual void foo() const { std::cout << "Base::foo()" << std::endl; }
    virtual ~Base() = default;
};

struct Derived : Base {
    void foo() const override { std::cout << "Derived::foo()" << std::endl; }
    int extra = 42;
};

int main() {
    Derived d;
    d.extra = 123;

    // 错误用法：发生对象切片！
    std::unique_ptr<Base> p = std::make_unique<Derived>(d);  
    // 上面这行会把d当作Base拷贝一份，Derived部分丢失

    p.get()->foo(); // 输出啥？
    // 尝试访问Derived部分
    Base* bptr = p.get();
    Derived* dptr = dynamic_cast<Derived*>(bptr);
    if(dptr) {
        std::cout << "extra: " << dptr->extra << std::endl;
    } else {
        std::cout << "dynamic_cast失败，Derived部分已经丢失！" << std::endl;
    }
}