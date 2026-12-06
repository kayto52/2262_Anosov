#include <iostream>
#include "box.cpp"

int main() {
    box *x = new box(10, 8, 5);
    box *y = new box(4, 3, 2);

    std::cout << "box x volume = " << x->volume() << std::endl;
    std::cout << "box x surface area = " << x->surface() << std::endl;

    std::cout << "box y volume = " << y->volume() << std::endl;
    std::cout << "box y surface area = " << y->surface() << std::endl;

    delete x;
    delete y;
    return 0;
}
