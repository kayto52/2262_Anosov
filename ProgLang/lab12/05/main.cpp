#include <iostream>

int main() {
    int *x = new int(10);
    int *y = new int(20);

    *x = *y;
    *x = 30;
    std::cout << "*x = *y: *x = " << *x << ", *y = " << *y << std::endl;

    delete x;
    x = y;
    *x = 40;
    std::cout << "x = y:   *x = " << *x << ", *y = " << *y << std::endl;

    delete y;
    return 0;
}
