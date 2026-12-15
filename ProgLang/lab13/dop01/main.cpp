#include <iostream>
#include <string>

int main() {
    std::string s1 = "привет";
    std::string s2 = "языки программирования";

    std::cout << "Short string:" << std::endl;
    std::cout << "&s1:    " << &s1 << std::endl;
    std::cout << "&s1[0]: " << (void*)&s1[0] << std::endl;

    std::cout << std::endl;
    std::cout << "Long string:" << std::endl;
    std::cout << "&s2:    " << &s2 << std::endl;
    std::cout << "&s2[0]: " << (void*)&s2[0] << std::endl;

    return 0;
}
