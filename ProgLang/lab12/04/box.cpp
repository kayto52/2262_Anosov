#include <iostream>

class box {
private:
    double length;
    double width;
    double height;
    static int count;
public:
    box(double l, double w, double h) : length(l), width(w), height(h) {
        count++;
    }
    double volume();
    double surface();
    void addr();
};

int box::count = 0;

double box::volume() {
    return length * width * height;
}

double box::surface() {
    return 2 * (length * width + length * height + width * height);
}

void box::addr() {
    std::cout << "object: " << this << " --- " << this + 1 << std::endl;
    std::cout << "length: " << &length << " --- " << std::endl;
    std::cout << "width:  " << &width << " --- " << std::endl;
    std::cout << "height: " << &height << " --- " << std::endl;
    std::cout << "count:  " << &count << " --- " << std::endl;
}
