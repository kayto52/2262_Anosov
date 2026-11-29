#include <iostream>

int x[100010001];

int foo() {
    return x[100010000];
}

int main() {
    std::cout << foo();
    return 0;
}
