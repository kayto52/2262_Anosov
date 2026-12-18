#include <iostream>
#include <string>

template <typename T1, typename T2, typename T3>
struct triplex {
    T1 first;
    T2 second;
    T3 third;

    triplex(const T1& a, const T2& b, const T3& c) : first(a), second(b), third(c) {}
};

int main() {
    triplex<int, double, std::string> t(10, 3.5, "ok");
    std::cout << t.first << " " << t.second << " " << t.third << std::endl;
    return 0;
}
