#include <iostream>
#include "package.cpp"

int main() {
    package p1(10, 8, 5, 1, 1000, 2);
    std::cout << "Stack &p1 = " << &p1 << ", sizeof = " << sizeof(p1) << std::endl;
    p1.addr();
    std::cout << "delivery_price = " << p1.delivery_price() << std::endl;

    package *p2 = new package(12, 6, 4, 1, 2000, 1);
    std::cout << std::endl;
    std::cout << "Heap p2 = " << p2 << ", sizeof = " << sizeof(*p2) << std::endl;
    p2->addr();

    box *pb = p2;
    extbox *pe = p2;
    contents *pc = p2;
    std::cout << std::endl;
    std::cout << "Pointers:" << std::endl;
    std::cout << "box*:      " << pb << std::endl;
    std::cout << "extbox*:   " << pe << std::endl;
    std::cout << "contents*: " << pc << std::endl;

    delete p2;
    return 0;
}
