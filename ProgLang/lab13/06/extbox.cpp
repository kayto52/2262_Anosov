#pragma once
#include <iostream>
#include "box.cpp"

class extbox : public box {
protected:
    double thickness;
public:
    extbox(double len, double wid, double hei, double thick)
        : box(len, wid, hei), thickness(thick) {}

    double volume() override;
    void addr() override;
    void print() override;
};

double extbox::volume() {
    return (length - 2 * thickness) * (width - 2 * thickness) * (height - 2 * thickness);
}

void extbox::addr() {
    box::addr();
    std::cout << "thick = " << &thickness << std::endl;
}

void extbox::print() {
    box::print();
    std::cout << ", thick: " << thickness;
}
