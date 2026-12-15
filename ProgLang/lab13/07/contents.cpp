#pragma once
#include <iostream>

class contents {
protected:
    double price;
    double fragility;
public:
    contents(double p, double f) : price(p), fragility(f) {}
    virtual ~contents() {}

    virtual double delivery_price() {
        return price * 0.05 + fragility * 100;
    }
    virtual void addr() {
        std::cout << "price:  " << &price << std::endl;
        std::cout << "fragil: " << &fragility << std::endl;
    }
};
