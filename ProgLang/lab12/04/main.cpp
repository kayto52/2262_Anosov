#include <iostream>
#include "box.cpp"

int main() {
    box a(10, 8, 5);
    std::cout << "stack object:" << std::endl;
    a.addr();

    static box b(6, 4, 2);
    std::cout << "static object:" << std::endl;
    b.addr();

    box *c = new box(15, 5, 3);
    std::cout << "heap object:" << std::endl;
    c->addr();

    delete c;
    return 0;
}
