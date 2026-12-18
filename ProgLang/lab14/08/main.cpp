#include <iostream>
#include <vector>

template <typename T>
class numerator {
private:
    int id;
    T value;
public:
    static int count;

    numerator(T val) : id(count++), value(val) {}

    int getid() const { return id; }
    T getval() const { return value; }
};

template <typename T>
int numerator<T>::count = 0;

int main() {
    numerator x = 10, y = 20;
    std::cout << "x " << x.getid() << " " << x.getval() << std::endl;
    std::cout << "y " << y.getid() << " " << y.getval() << std::endl;

    std::vector<numerator<int>> v = {5, 4, 3, 2, 1};
    for (const auto& item : v) {
        std::cout << item.getid() << " " << item.getval() << std::endl;
    }

    numerator<double> a = 1.5, b = 2.5;
    std::cout << "a " << a.getid() << " " << a.getval() << std::endl;
    std::cout << "b " << b.getid() << " " << b.getval() << std::endl;

    return 0;
}
