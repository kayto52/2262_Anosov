#include <iostream>

int foo() {
    static int x[100010001];
    return x[100010000];
}

int main() {
    std::cout << foo();
    return 0;
}
