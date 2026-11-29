#include <iostream>

int G1[128] = {0};
int G2[128] = {0};

void foo() {
    static int S1[128] = {0};
    static int S2[128] = {0};

    int L1[128] = {0};
    int L2[128] = {0};

    int *H1 = new int[128]{0};
    int *H2 = new int[128]{0};

    std::cout << "Global: " << &G1[0] << " " << G1 + 128 << " " << &G2[0] << " " << G2 + 128 << std::endl;
    std::cout << "Static: " << &S1[0] << " " << S1 + 128 << " " << &S2[0] << " " << S2 + 128 << std::endl;
    std::cout << "Local:  " << &L1[0] << " " << L1 + 128 << " " << &L2[0] << " " << L2 + 128 << std::endl;
    std::cout << "Heap:   " << &H1[0] << " " << H1 + 128 << " " << &H2[0] << " " << H2 + 128 << std::endl;

    H1[0]++;
    G1[0]++;
    L1[0]++;
    S1[0]++;

    std::cout << H1[0] << " " << G1[0] << " " << L1[0] << " " << S1[0] << std::endl;
    std::cout << std::endl;

    delete[] H1;
    delete[] H2;
}

void bar() {
    foo();
}

int main() {
    foo();
    bar();
    foo();
    return 0;
}
