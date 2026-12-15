#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double len, double wid, double hei) : length(len), width(wid), height(hei) {}

    virtual double volume();
    virtual void addr();
    virtual void print();
};

double box::volume() {
    return length * width * height;
}

void box::addr() {
    std::cout << "length: " << &length << std::endl;
    std::cout << "width:  " << &width << std::endl;
    std::cout << "height: " << &height << std::endl;
}

void box::print() {
    std::cout << "length: " << length << std::endl;
    std::cout << "width:  " << width << std::endl;
    std::cout << "height: " << height << std::endl;
}
