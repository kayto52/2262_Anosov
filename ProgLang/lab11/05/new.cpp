#include <iostream>

int foo() {
    int *x = new int[100010001];
    int res = x[100010000];
    delete[] x;
    return res;
}

int main() {
    std::cout << foo();
    return 0;
}
