#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;
public:
    box(double len, double wid, double hei) : length(len), width(wid), height(hei) {}
    virtual ~box() {}

    virtual double volume() { return length * width * height; }
    virtual void addr() {
        std::cout << "length: " << &length << std::endl;
        std::cout << "width:  " << &width << std::endl;
        std::cout << "height: " << &height << std::endl;
    }
};
